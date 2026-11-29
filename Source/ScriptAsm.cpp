#include "ScriptAsm.hpp"
#include "ScriptCodec.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <limits.h>
#include <unistd.h>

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

static bool IsInsideGameData(const std::string& path) {
    char resolved[PATH_MAX];
    if (realpath(path.c_str(), resolved)) {
        std::string r(resolved);
        if (r.find("/Rockstar Games/GTA2/data") != std::string::npos ||
            r.find("/GTA2/data") != std::string::npos ||
            r.find("assets/data") != std::string::npos) {
            return true;
        }
    }
    if (path.find("/Rockstar Games/GTA2/data") != std::string::npos ||
        path.find("/GTA2/data") != std::string::npos ||
        path.find("assets/data") != std::string::npos) {
        return true;
    }
    if (const char* pDataDir = std::getenv("GTA2_DATA_DIR")) {
        if (*pDataDir && path.find(pDataDir) != std::string::npos) {
            return true;
        }
    }
    return false;
}

struct AsmLine {
    int line_num;
    std::string text;
};

static std::vector<std::string> Tokenize(const std::string& s) {
    std::vector<std::string> tokens;
    std::string token;
    for (char c : s) {
        if (isspace(static_cast<unsigned char>(c))) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token += c;
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

static bool ParseAsmFile(const std::string& file_path, std::vector<u8>& out_binary, std::string& out_error) {
    std::ifstream ifs(file_path);
    if (!ifs.good()) {
        out_error = file_path + ": error: could not open file";
        return false;
    }

    std::vector<AsmLine> lines;
    std::string raw_line;
    int line_counter = 0;
    while (std::getline(ifs, raw_line)) {
        line_counter++;
        size_t comment = raw_line.find(';');
        size_t hash = raw_line.find('#');
        if (hash != std::string::npos && (comment == std::string::npos || hash < comment)) {
            comment = hash;
        }
        size_t slash = raw_line.find("//");
        if (slash != std::string::npos && (comment == std::string::npos || slash < comment)) {
            comment = slash;
        }
        if (comment != std::string::npos) {
            raw_line = raw_line.substr(0, comment);
        }
        // Trim leading and trailing whitespace
        size_t start = raw_line.find_first_not_of(" \t\r\n");
        size_t end = raw_line.find_last_not_of(" \t\r\n");
        if (start != std::string::npos && end != std::string::npos) {
            lines.push_back({ line_counter, raw_line.substr(start, end - start + 1) });
        }
    }

    if (lines.empty()) {
        out_error = file_path + ":1: error: empty .scrasm file";
        return false;
    }

    // 1. First line must be .scrasm 1
    if (lines[0].text != ".scrasm 1") {
        out_error = file_path + ":" + std::to_string(lines[0].line_num) + ": error: invalid header, expected '.scrasm 1'";
        return false;
    }

    char layout = '\0';
    s32 base_idx = -1;
    s32 start_cmd = -1;
    u16 base_offset = 0;
    std::map<u16, u16> bp_map; // idx -> offset
    std::map<u16, int> bp_lines; // idx -> line number

    struct ParsedRec {
        int line_num;
        DecodedRecord rec;
    };
    std::vector<ParsedRec> rec_list;

    struct ParsedBytes {
        int line_num;
        size_t offset;
        std::vector<u8> bytes;
    };
    std::vector<ParsedBytes> bytes_list;

    u16 strtab_size = 0;
    std::vector<u8> strtab_bytes;
    bool has_strtab = false;

    // Parse all directives
    for (size_t li = 1; li < lines.size(); ++li) {
        const auto& al = lines[li];
        std::vector<std::string> tokens = Tokenize(al.text);
        if (tokens.empty()) continue;

        const std::string& dir = tokens[0];

        if (dir == ".layout") {
            if (tokens.size() < 2 || (tokens[1] != "A" && tokens[1] != "B")) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: invalid .layout, expected A or B";
                return false;
            }
            layout = tokens[1][0];
        } else if (dir == ".base") {
            if (tokens.size() < 2) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: missing argument for .base";
                return false;
            }
            base_idx = std::stoi(tokens[1]);
        } else if (dir == ".start") {
            if (tokens.size() < 2) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: missing argument for .start";
                return false;
            }
            start_cmd = std::stoi(tokens[1]);
        } else if (dir == ".base_offset") {
            if (tokens.size() < 2) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: missing argument for .base_offset";
                return false;
            }
            base_offset = static_cast<u16>(std::stoul(tokens[1]));
        } else if (dir == ".bp" || dir == ".baseptr" || dir == ".base_ptr") {
            if (layout == '\0') {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: .layout must appear before any .bp";
                return false;
            }
            if (tokens.size() < 3) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: invalid .bp directive, expected '.bp <idx> @<offset>'";
                return false;
            }
            u16 idx = static_cast<u16>(std::stoul(tokens[1]));
            std::string off_str = tokens[2];
            if (off_str.empty() || off_str[0] != '@') {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: offset must start with '@'";
                return false;
            }
            u16 off = static_cast<u16>(std::stoul(off_str.substr(1)));
            if (bp_map.find(idx) != bp_map.end()) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: duplicate base pointer index " + std::to_string(idx) +
                            " (previously defined at line " + std::to_string(bp_lines[idx]) + ")";
                return false;
            }
            bp_map[idx] = off;
            bp_lines[idx] = al.line_num;
        } else if (dir == ".rec") {
            if (layout == '\0') {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: .layout must appear before any .rec";
                return false;
            }
            if (tokens.size() < 3) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: malformed .rec line";
                return false;
            }
            u16 idx = static_cast<u16>(std::stoul(tokens[1]));
            std::string op_name = tokens[2];

            DecodedRecord rec;
            rec.cmd_this = static_cast<s16>(idx);
            rec.opcode_name = op_name;

            bool found_next = false;
            bool found_ret = false;

            if (op_name.rfind("UNKNOWN_0x", 0) == 0) {
                rec.is_unknown = true;
                rec.opcode = static_cast<u16>(std::stoul(op_name.substr(10), nullptr, 16));
                for (size_t ti = 3; ti < tokens.size(); ++ti) {
                    const std::string& tok = tokens[ti];
                    size_t eq = tok.find('=');
                    if (eq == std::string::npos) continue;
                    std::string k = tok.substr(0, eq);
                    std::string v = tok.substr(eq + 1);
                    if (k == "raw") {
                        rec.raw_hex = v;
                    } else if (k == "next") {
                        found_next = true;
                        if (v == "FFFF" || v == "0xFFFF" || v == "-1") rec.cmd_next = -1;
                        else rec.cmd_next = static_cast<s16>(std::stoi(v));
                    } else if (k == "ret") {
                        found_ret = true;
                        rec.return_value = static_cast<s16>(std::stoi(v));
                    }
                }
                rec.record_size = 8 + (rec.raw_hex.size() / 2);
            } else {
                const ScriptOpcodeInfo* info = FindOpcodeInfoByName(op_name.c_str());
                if (!info) {
                    out_error = file_path + ":" + std::to_string(al.line_num) + ": error: unknown opcode '" + op_name + "'";
                    return false;
                }
                rec.opcode = info->opcode;
                rec.record_size = info->record_size;

                std::map<std::string, std::string> field_vals;
                for (size_t ti = 3; ti < tokens.size(); ++ti) {
                    const std::string& tok = tokens[ti];
                    size_t eq = tok.find('=');
                    if (eq == std::string::npos) continue;
                    std::string k = tok.substr(0, eq);
                    std::string v = tok.substr(eq + 1);
                    if (k == "next") {
                        found_next = true;
                        if (v == "FFFF" || v == "0xFFFF" || v == "-1") rec.cmd_next = -1;
                        else rec.cmd_next = static_cast<s16>(std::stoi(v));
                    } else if (k == "ret") {
                        found_ret = true;
                        rec.return_value = static_cast<s16>(std::stoi(v));
                    } else {
                        field_vals[k] = v;
                        rec.fields.push_back({ k, v });
                    }
                }

                // Validate that all required fields for this opcode are present
                for (u8 fi = 0; fi < info->field_count; ++fi) {
                    const char* req_name = info->fields[fi].name;
                    if (field_vals.find(req_name) == field_vals.end()) {
                        // Check if it's a pad field and any pad was provided
                        bool has_pad = (strncmp(req_name, "pad", 3) == 0 && field_vals.find("pad") != field_vals.end());
                        if (!has_pad) {
                            out_error = file_path + ":" + std::to_string(al.line_num) + ": error: missing field '" +
                                        req_name + "' for opcode '" + op_name + "'";
                            return false;
                        }
                    }
                }
            }

            if (!found_next) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: missing required 'next' field in .rec";
                return false;
            }
            if (!found_ret) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: missing required 'ret' field in .rec";
                return false;
            }

            rec_list.push_back({ al.line_num, rec });
        } else if (dir == ".bytes") {
            if (tokens.size() < 3) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: malformed .bytes directive, expected '.bytes @<offset> <hex...>'";
                return false;
            }
            std::string off_str = tokens[1];
            if (off_str.empty() || off_str[0] != '@') {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: offset must start with '@'";
                return false;
            }
            size_t off = std::stoul(off_str.substr(1));
            std::vector<u8> bvec;
            for (size_t ti = 2; ti < tokens.size(); ++ti) {
                bvec.push_back(static_cast<u8>(std::stoul(tokens[ti], nullptr, 16)));
            }
            bytes_list.push_back({ al.line_num, off, bvec });
        } else if (dir == ".strtab") {
            if (tokens.size() < 3) {
                out_error = file_path + ":" + std::to_string(al.line_num) + ": error: malformed .strtab directive, expected '.strtab <size> <hex...>'";
                return false;
            }
            strtab_size = static_cast<u16>(std::stoul(tokens[1]));
            for (size_t ti = 2; ti < tokens.size(); ++ti) {
                strtab_bytes.push_back(static_cast<u8>(std::stoul(tokens[ti], nullptr, 16)));
            }
            has_strtab = true;
        } else {
            out_error = file_path + ":" + std::to_string(al.line_num) + ": error: unrecognized directive '" + dir + "'";
            return false;
        }
    }

    if (layout == '\0') {
        out_error = file_path + ": error: missing .layout directive";
        return false;
    }
    if (layout == 'B' && (base_idx < 0 || start_cmd < 0)) {
        out_error = file_path + ": error: layout B requires .base and .start directives";
        return false;
    }

    // Determine total binary size
    size_t total_size = 0;
    if (layout == 'A') {
        total_size = 82656;
    } else {
        // Layout B: size = 8 + 3072 + remainder
        size_t max_sdata_end = 0;
        for (const auto& pr : rec_list) {
            u16 rel_off = bp_map[static_cast<u16>(pr.rec.cmd_this)];
            max_sdata_end = std::max(max_sdata_end, static_cast<size_t>(rel_off + pr.rec.record_size));
        }
        for (const auto& pb : bytes_list) {
            max_sdata_end = std::max(max_sdata_end, pb.offset + pb.bytes.size());
        }
        total_size = 8 + 3072 + max_sdata_end;
    }

    out_binary.assign(total_size, 0);
    std::vector<bool> written(total_size, false);
    std::vector<int> write_line(total_size, 0);

    auto WriteChecked = [&](size_t off, u8 val, int line_num) -> bool {
        if (off >= total_size) {
            out_error = file_path + ":" + std::to_string(line_num) + ": error: write out of bounds at offset " + std::to_string(off);
            return false;
        }
        if (written[off] && out_binary[off] != val) {
            out_error = file_path + ":" + std::to_string(line_num) + ": error: overlapping write at byte offset " +
                        std::to_string(off) + " (existing 0x" + std::to_string(out_binary[off]) +
                        " from line " + std::to_string(write_line[off]) + ", new 0x" + std::to_string(val) + ")";
            return false;
        }
        out_binary[off] = val;
        written[off] = true;
        write_line[off] = line_num;
        return true;
    };

    if (layout == 'A') {
        // Base pointer table: 0..11999
        for (const auto& bp : bp_map) {
            u16 idx = bp.first;
            u16 off = bp.second;
            if (idx >= 6000) {
                out_error = file_path + ":" + std::to_string(bp_lines[idx]) + ": error: base pointer index out of bounds (> 5999)";
                return false;
            }
            u8 b0 = static_cast<u8>(off & 0xFF);
            u8 b1 = static_cast<u8>((off >> 8) & 0xFF);
            if (!WriteChecked(idx * 2, b0, bp_lines[idx]) || !WriteChecked(idx * 2 + 1, b1, bp_lines[idx])) return false;
        }
        // Mark remaining unwritten base pointer table bytes as 0
        for (size_t i = 0; i < 12000; ++i) {
            if (!written[i]) {
                written[i] = true;
                out_binary[i] = 0;
            }
        }

        // Records: file offset 12000 + rel_off
        for (const auto& pr : rec_list) {
            u16 idx = static_cast<u16>(pr.rec.cmd_this);
            if (bp_map.find(idx) == bp_map.end()) {
                out_error = file_path + ":" + std::to_string(pr.line_num) + ": error: record " + std::to_string(idx) + " has no matching .bp";
                return false;
            }
            u16 rel_off = bp_map[idx];
            size_t f_off = 12000 + rel_off;

            std::vector<u8> rec_bytes(pr.rec.record_size, 0);
            std::string enc_err;
            if (!EncodeRecord(pr.rec, rec_bytes.data(), rec_bytes.size(), enc_err)) {
                out_error = file_path + ":" + std::to_string(pr.line_num) + ": error: " + enc_err;
                return false;
            }

            for (size_t b = 0; b < rec_bytes.size(); ++b) {
                if (!WriteChecked(f_off + b, rec_bytes[b], pr.line_num)) return false;
            }
        }

        // .bytes
        for (const auto& pb : bytes_list) {
            size_t f_off = 12000 + pb.offset;
            for (size_t b = 0; b < pb.bytes.size(); ++b) {
                if (!WriteChecked(f_off + b, pb.bytes[b], pb.line_num)) return false;
            }
        }

        // String table: 77536 (table_size), 77538..82655 (5118 bytes)
        if (!WriteChecked(77536, static_cast<u8>(strtab_size & 0xFF), 1) ||
            !WriteChecked(77537, static_cast<u8>((strtab_size >> 8) & 0xFF), 1)) {
            return false;
        }
        for (size_t b = 0; b < strtab_bytes.size(); ++b) {
            if (!WriteChecked(77538 + b, strtab_bytes[b], 1)) return false;
        }

    } else {
        // Layout B
        u32 remainder = static_cast<u32>(total_size - 8 - 3072);
        // Header
        WriteChecked(0, static_cast<u8>(base_idx & 0xFF), 1);
        WriteChecked(1, static_cast<u8>((base_idx >> 8) & 0xFF), 1);
        WriteChecked(2, static_cast<u8>(start_cmd & 0xFF), 1);
        WriteChecked(3, static_cast<u8>((start_cmd >> 8) & 0xFF), 1);
        WriteChecked(4, static_cast<u8>(remainder & 0xFF), 1);
        WriteChecked(5, static_cast<u8>((remainder >> 8) & 0xFF), 1);
        WriteChecked(6, static_cast<u8>((remainder >> 16) & 0xFF), 1);
        WriteChecked(7, static_cast<u8>((remainder >> 24) & 0xFF), 1);

        // Base pointer slice (8..3079)
        for (const auto& bp : bp_map) {
            u16 idx = bp.first;
            u16 rel_off = bp.second;
            if (idx < base_idx || idx >= base_idx + 1536) {
                out_error = file_path + ":" + std::to_string(bp_lines[idx]) + ": error: base pointer index out of slice range (" +
                            std::to_string(base_idx) + ".." + std::to_string(base_idx + 1535) + ")";
                return false;
            }
            u16 slot = idx - base_idx;
            u16 val = base_offset + rel_off;
            u8 b0 = static_cast<u8>(val & 0xFF);
            u8 b1 = static_cast<u8>((val >> 8) & 0xFF);
            if (!WriteChecked(8 + slot * 2, b0, bp_lines[idx]) || !WriteChecked(8 + slot * 2 + 1, b1, bp_lines[idx])) return false;
        }
        // Zero unwritten slots in slice
        for (size_t i = 8; i < 8 + 3072; ++i) {
            if (!written[i]) {
                written[i] = true;
                out_binary[i] = 0;
            }
        }

        // Records
        for (const auto& pr : rec_list) {
            u16 idx = static_cast<u16>(pr.rec.cmd_this);
            if (bp_map.find(idx) == bp_map.end()) {
                out_error = file_path + ":" + std::to_string(pr.line_num) + ": error: record " + std::to_string(idx) + " has no matching .bp";
                return false;
            }
            u16 rel_off = bp_map[idx];
            size_t f_off = 3080 + rel_off;

            std::vector<u8> rec_bytes(pr.rec.record_size, 0);
            std::string enc_err;
            if (!EncodeRecord(pr.rec, rec_bytes.data(), rec_bytes.size(), enc_err)) {
                out_error = file_path + ":" + std::to_string(pr.line_num) + ": error: " + enc_err;
                return false;
            }

            for (size_t b = 0; b < rec_bytes.size(); ++b) {
                if (!WriteChecked(f_off + b, rec_bytes[b], pr.line_num)) return false;
            }
        }

        // .bytes
        for (const auto& pb : bytes_list) {
            size_t f_off = 3080 + pb.offset;
            for (size_t b = 0; b < pb.bytes.size(); ++b) {
                if (!WriteChecked(f_off + b, pb.bytes[b], pb.line_num)) return false;
            }
        }
    }

    // 7. Full coverage check: every byte must be written
    for (size_t i = 0; i < total_size; ++i) {
        if (!written[i]) {
            out_error = file_path + ": error: uncovered byte at offset " + std::to_string(i);
            return false;
        }
    }

    return true;
}

int ScriptAsm_Main(int argc, char** argv) {
    std::vector<std::string> input_files;
    std::string out_dir = "./proprietary/scripts";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--assemble-script") {
            if (i + 1 < argc) {
                input_files.push_back(argv[++i]);
            }
        } else if (arg == "--assemble-out") {
            if (i + 1 < argc) {
                out_dir = argv[++i];
            }
        }
    }

    if (input_files.empty()) {
        std::cerr << "Usage: gta2 --assemble-script <file.scrasm> [--assemble-out <dir>]\n";
        return 1;
    }

    // Rule: refuse to write into the game data directory
    if (IsInsideGameData(out_dir)) {
        std::cerr << "Error: Assembler refuses to write into the game data directory: " << out_dir << "\n";
        return 1;
    }

    EnsureDir(out_dir);

    bool all_ok = true;
    for (const auto& in_path : input_files) {
        std::string stem = GetStem(in_path);
        std::string out_path = out_dir + "/" + stem + ".SCR";

        if (IsInsideGameData(out_path)) {
            std::cerr << "Error: Assembler refuses to write into the game data directory: " << out_path << "\n";
            all_ok = false;
            continue;
        }

        std::vector<u8> binary;
        std::string err;
        if (!ParseAsmFile(in_path, binary, err)) {
            std::cerr << err << "\n";
            all_ok = false;
            continue;
        }

        std::ofstream ofs(out_path, std::ios::binary | std::ios::trunc);
        if (!ofs.good()) {
            std::cerr << "Error: Could not write output file: " << out_path << "\n";
            all_ok = false;
            continue;
        }

        ofs.write(reinterpret_cast<const char*>(binary.data()), binary.size());
        ofs.close();

        std::cout << "Assembled " << in_path << " -> " << out_path << " (" << binary.size() << " bytes)\n";
    }

    return all_ok ? 0 : 1;
}

} // namespace gta2
