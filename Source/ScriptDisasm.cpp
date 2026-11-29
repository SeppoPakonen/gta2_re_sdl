#include "ScriptDisasm.hpp"
#include "ScriptCodec.hpp"
#include "EngineRunner.hpp"
#include "hal/HalContext.hpp"
#include "hal/IFileSystem.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <iostream>
#include <sys/stat.h>
#include <sys/types.h>

namespace gta2 {

static bool EnsureDir(const std::string& path) {
    if (path.empty()) return true;
    size_t pos = 0;
    while ((pos = path.find('/', pos + 1)) != std::string::npos) {
        std::string sub = path.substr(0, pos);
        mkdir(sub.c_str(), 0755);
    }
    mkdir(path.c_str(), 0755);
    return true;
}

static std::string GetStem(const std::string& path) {
    size_t slash = path.find_last_of("/\\");
    std::string filename = (slash != std::string::npos) ? path.substr(slash + 1) : path;
    size_t dot = filename.find_last_of('.');
    return (dot != std::string::npos) ? filename.substr(0, dot) : filename;
}

static bool ReadWholeFile(const std::string& path, std::vector<u8>& out_bytes) {
    // 1. Try reading directly from filesystem if path has slash or exists
    std::ifstream ifs(path, std::ios::binary);
    if (ifs.good()) {
        ifs.seekg(0, std::ios::end);
        size_t sz = static_cast<size_t>(ifs.tellg());
        ifs.seekg(0, std::ios::beg);
        out_bytes.resize(sz);
        ifs.read(reinterpret_cast<char*>(out_bytes.data()), sz);
        return true;
    }

    // 2. Try through VFS
    auto* vfs = hal::GetHal().pFileSystem;
    if (vfs) {
        if (vfs->ReadEntireFile(path.c_str(), out_bytes)) {
            return true;
        }
        std::string sub = "data/" + path;
        if (vfs->ReadEntireFile(sub.c_str(), out_bytes)) {
            return true;
        }
        std::string resolved = vfs->ResolvePath(path.c_str());
        if (!resolved.empty()) {
            std::ifstream rifs(resolved, std::ios::binary);
            if (rifs.good()) {
                rifs.seekg(0, std::ios::end);
                size_t sz = static_cast<size_t>(rifs.tellg());
                rifs.seekg(0, std::ios::beg);
                out_bytes.resize(sz);
                rifs.read(reinterpret_cast<char*>(out_bytes.data()), sz);
                return true;
            }
        }
    }

    return false;
}

struct DisasmResult {
    bool success = false;
    std::string error;
    size_t file_size = 0;
    size_t covered_bytes = 0;
    size_t record_count = 0;
    size_t reachable_count = 0;
    size_t unreachable_count = 0;
    size_t unknown_opcode_count = 0;
    std::set<s16> return_values;
    char layout = '?';
};

static DisasmResult DisassembleFile(const std::vector<u8>& data, std::ostream& os) {
    DisasmResult res;
    res.file_size = data.size();
    if (res.file_size < 3080) {
        res.error = "File size too small to be a valid GTA2 .SCR file (< 3080 bytes)";
        return res;
    }

    std::vector<bool> covered(data.size(), false);

    if (res.file_size == 82656) {
        // Layout A
        res.layout = 'A';
        os << "#!/usr/bin/env gta2\n";
        os << ".scrasm 1\n";
        os << ".layout A\n";

        // Base pointer table is at 0..11999 (6000 u16 entries)
        std::vector<std::pair<u16, u16>> valid_bps; // (index, offset_in_script_data)
        for (u16 i = 0; i < 6000; ++i) {
            u16 bp = ReadU16(data.data() + i * 2);
            if (bp != 0) {
                valid_bps.push_back({ i, bp });
            }
        }
        for (size_t i = 0; i < 12000; ++i) covered[i] = true;

        for (const auto& bp : valid_bps) {
            os << ".baseptr " << bp.first << " @" << bp.second << "\n";
        }

        const u8* sdata = data.data() + 12000;
        size_t sdata_len = 65536;
        std::vector<DecodedRecord> records;
        std::map<s16, size_t> cmd_this_to_rec;

        for (const auto& bp : valid_bps) {
            u16 rel_off = bp.second;
            if (rel_off >= sdata_len) {
                res.error = "Base pointer offset exceeds script data bounds";
                return res;
            }

            DecodedRecord rec;
            std::string err;
            if (!DecodeRecord(sdata + rel_off, sdata_len - rel_off, rec, err)) {
                res.error = "Failed decoding record at offset " + std::to_string(rel_off) + ": " + err;
                return res;
            }

            if (rec.is_unknown) res.unknown_opcode_count++;
            res.return_values.insert(rec.return_value);

            // Mark bytes as covered
            size_t f_start = 12000 + rel_off;
            size_t f_end = std::min(f_start + rec.record_size, (size_t)77536);
            for (size_t b = f_start; b < f_end; ++b) covered[b] = true;

            cmd_this_to_rec[rec.cmd_this] = records.size();
            records.push_back(rec);
            os << FormatRecord(rec) << "\n";
        }
        res.record_count = records.size();

        // Calculate reachability starting at record 1 (or LEVELSTART)
        std::set<s16> reachable;
        s16 cur = 1;
        while (cur != -1 && static_cast<u16>(cur) != 0xFFFF && reachable.find(cur) == reachable.end()) {
            reachable.insert(cur);
            auto it = cmd_this_to_rec.find(cur);
            if (it == cmd_this_to_rec.end()) break;
            cur = records[it->second].cmd_next;
        }
        res.reachable_count = reachable.size();
        res.unreachable_count = (res.record_count >= res.reachable_count) ? (res.record_count - res.reachable_count) : 0;

        // Uncovered ranges in script data
        size_t off = 0;
        while (off < sdata_len) {
            size_t f_off = 12000 + off;
            if (!covered[f_off]) {
                size_t start = off;
                while (off < sdata_len && !covered[12000 + off]) {
                    covered[12000 + off] = true;
                    off++;
                }
                // Emit .bytes in chunks of up to 32 bytes
                size_t cur_chunk = start;
                while (cur_chunk < off) {
                    size_t chunk_len = std::min((size_t)32, off - cur_chunk);
                    os << ".bytes @" << cur_chunk;
                    for (size_t b = 0; b < chunk_len; ++b) {
                        char hbuf[4];
                        snprintf(hbuf, sizeof(hbuf), " %02x", sdata[cur_chunk + b]);
                        os << hbuf;
                    }
                    os << "\n";
                    cur_chunk += chunk_len;
                }
            } else {
                off++;
            }
        }

        // String table: 77536 is u16 tableSize, 77538 is 5118 bytes of entries
        u16 table_size = ReadU16(data.data() + 77536);
        covered[77536] = true;
        covered[77537] = true;
        for (size_t b = 77538; b < 82656; ++b) covered[b] = true;

        os << ".strtab " << table_size;
        for (size_t b = 77538; b < 82656; ++b) {
            char hbuf[4];
            snprintf(hbuf, sizeof(hbuf), " %02x", data[b]);
            os << hbuf;
        }
        os << "\n";

    } else {
        // Layout B
        res.layout = 'B';
        u16 base_ptr_idx = ReadU16(data.data());
        u16 start_cmd = ReadU16(data.data() + 2);
        u32 remainder = ReadU32(data.data() + 4);

        if (data.size() != 8 + 3072 + remainder) {
            res.error = "Layout B file size mismatch (expected 8 + 3072 + " + std::to_string(remainder) + " = " + std::to_string(8 + 3072 + remainder) + ", got " + std::to_string(data.size()) + ")";
            return res;
        }

        for (size_t i = 0; i < 8 + 3072; ++i) covered[i] = true;

        os << "#!/usr/bin/env gta2\n";
        os << ".scrasm 1\n";
        os << ".layout B\n";
        os << ".base " << base_ptr_idx << "\n";
        os << ".start " << start_cmd << "\n";

        // Read 1536 base pointers
        u16 base_offset = ReadU16(data.data() + 8);
        os << ".base_offset " << base_offset << "\n";

        std::vector<std::pair<u16, u16>> valid_bps; // (idx, rel_off)
        for (u16 i = 0; i < 1536; ++i) {
            u16 bp = ReadU16(data.data() + 8 + i * 2);
            if (bp != 0) {
                u16 rel_off = bp - base_offset;
                valid_bps.push_back({ static_cast<u16>(base_ptr_idx + i), rel_off });
            }
        }

        for (const auto& bp : valid_bps) {
            os << ".baseptr " << bp.first << " @" << bp.second << "\n";
        }

        const u8* sdata = data.data() + 3080;
        size_t sdata_len = remainder;
        std::vector<DecodedRecord> records;
        std::map<s16, size_t> cmd_this_to_rec;

        for (const auto& bp : valid_bps) {
            u16 rel_off = bp.second;
            if (rel_off >= sdata_len) {
                res.error = "Base pointer offset exceeds mission remainder bounds";
                return res;
            }

            DecodedRecord rec;
            std::string err;
            if (!DecodeRecord(sdata + rel_off, sdata_len - rel_off, rec, err)) {
                res.error = "Failed decoding mission record at offset " + std::to_string(rel_off) + ": " + err;
                return res;
            }

            if (rec.is_unknown) res.unknown_opcode_count++;
            res.return_values.insert(rec.return_value);

            size_t f_start = 3080 + rel_off;
            size_t f_end = std::min(f_start + rec.record_size, data.size());
            for (size_t b = f_start; b < f_end; ++b) covered[b] = true;

            cmd_this_to_rec[rec.cmd_this] = records.size();
            records.push_back(rec);
            os << FormatRecord(rec) << "\n";
        }
        res.record_count = records.size();

        // Reachability walk from start_cmd
        std::set<s16> reachable;
        s16 cur = start_cmd;
        while (cur != -1 && static_cast<u16>(cur) != 0xFFFF && reachable.find(cur) == reachable.end()) {
            reachable.insert(cur);
            auto it = cmd_this_to_rec.find(cur);
            if (it == cmd_this_to_rec.end()) break;
            cur = records[it->second].cmd_next;
        }
        res.reachable_count = reachable.size();
        res.unreachable_count = (res.record_count >= res.reachable_count) ? (res.record_count - res.reachable_count) : 0;

        // Uncovered remainder ranges
        size_t off = 0;
        while (off < sdata_len) {
            size_t f_off = 3080 + off;
            if (!covered[f_off]) {
                size_t start = off;
                while (off < sdata_len && !covered[3080 + off]) {
                    covered[3080 + off] = true;
                    off++;
                }
                size_t cur_chunk = start;
                while (cur_chunk < off) {
                    size_t chunk_len = std::min((size_t)32, off - cur_chunk);
                    os << ".bytes @" << cur_chunk;
                    for (size_t b = 0; b < chunk_len; ++b) {
                        char hbuf[4];
                        snprintf(hbuf, sizeof(hbuf), " %02x", sdata[cur_chunk + b]);
                        os << hbuf;
                    }
                    os << "\n";
                    cur_chunk += chunk_len;
                }
            } else {
                off++;
            }
        }
    }

    res.covered_bytes = 0;
    for (bool b : covered) {
        if (b) res.covered_bytes++;
    }
    res.success = (res.covered_bytes == res.file_size);
    return res;
}

int ScriptDisasm_Main(int argc, char** argv) {
    std::vector<std::string> input_files;
    std::string out_dir = "./proprietary/scripts";
    bool extract_check = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--extract-script") {
            if (i + 1 < argc) {
                input_files.push_back(argv[++i]);
            }
        } else if (arg == "--extract-out") {
            if (i + 1 < argc) {
                out_dir = argv[++i];
            }
        } else if (arg == "--extract-check") {
            extract_check = true;
        }
    }

    if (input_files.empty()) {
        std::cerr << "Usage: gta2 --extract-script <file.SCR> [--extract-out <dir>] [--extract-check]\n";
        return 1;
    }

    // Check proprietary output warning
    if (out_dir.find("proprietary") == std::string::npos) {
        std::cout << "[WARN] Output directory '" << out_dir << "' is outside proprietary/.\n"
                  << "       Extracted game data is proprietary and must never be committed.\n";
    }

    EngineRunner::SetupVfs();
    EnsureDir(out_dir);

    bool all_ok = true;
    for (const auto& path : input_files) {
        std::vector<u8> data;
        if (!ReadWholeFile(path, data)) {
            std::cerr << "Error: Could not open or read script file: " << path << "\n";
            all_ok = false;
            continue;
        }

        std::string stem = GetStem(path);
        std::string out_path = out_dir + "/" + stem + ".scrasm";
        std::ofstream ofs(out_path, std::ios::trunc);
        if (!ofs.good()) {
            std::cerr << "Error: Could not create output file: " << out_path << "\n";
            all_ok = false;
            continue;
        }

        DisasmResult res = DisassembleFile(data, ofs);
        ofs.close();

        if (!res.success) {
            std::cerr << "Error disassembling " << path << ": " << res.error << "\n";
            all_ok = false;
            continue;
        }

        std::cout << "Extracted " << path << " -> " << out_path << " (" << res.file_size << " bytes, layout " << res.layout << ")\n";

        if (extract_check) {
            double cov_pct = (res.file_size > 0) ? (100.0 * res.covered_bytes / res.file_size) : 0.0;
            std::cout << "  [CHECK] Coverage: " << res.covered_bytes << "/" << res.file_size
                      << " bytes (" << cov_pct << "%), records=" << res.record_count
                      << " (reachable=" << res.reachable_count << ", unreachable=" << res.unreachable_count
                      << "), unknown_opcodes=" << res.unknown_opcode_count << "\n";
        }
    }

    return all_ok ? 0 : 1;
}

} // namespace gta2
