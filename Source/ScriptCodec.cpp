#include "ScriptCodec.hpp"
#include <cstdio>
#include <cstring>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace gta2 {

#include "script_opcode_table.inc"

const ScriptOpcodeInfo* FindOpcodeInfo(u16 opcode) {
    for (size_t i = 0; i < sizeof(kScriptOpcodes) / sizeof(kScriptOpcodes[0]); ++i) {
        if (kScriptOpcodes[i].opcode == opcode) {
            return &kScriptOpcodes[i];
        }
    }
    return nullptr;
}

const ScriptOpcodeInfo* FindOpcodeInfoByName(const char* name) {
    if (!name) return nullptr;
    for (size_t i = 0; i < sizeof(kScriptOpcodes) / sizeof(kScriptOpcodes[0]); ++i) {
        if (strcasecmp(kScriptOpcodes[i].name, name) == 0) {
            return &kScriptOpcodes[i];
        }
    }
    return nullptr;
}

static std::string ToHex(const u8* data, size_t len) {
    std::string out;
    out.reserve(len * 2);
    char buf[4];
    for (size_t i = 0; i < len; ++i) {
        snprintf(buf, sizeof(buf), "%02x", data[i]);
        out += buf;
    }
    return out;
}

static bool FromHex(const std::string& hex, std::vector<u8>& out) {
    out.clear();
    std::string clean;
    for (char c : hex) {
        if (isxdigit(static_cast<unsigned char>(c))) {
            clean += c;
        }
    }
    if (clean.size() % 2 != 0) return false;
    out.reserve(clean.size() / 2);
    for (size_t i = 0; i < clean.size(); i += 2) {
        char byte_str[3] = { clean[i], clean[i+1], '\0' };
        out.push_back(static_cast<u8>(strtoul(byte_str, nullptr, 16)));
    }
    return true;
}

std::string FormatRecord(const DecodedRecord& rec) {
    std::ostringstream ss;
    ss << ".rec " << rec.cmd_this << " " << rec.opcode_name;

    if (rec.is_unknown) {
        ss << " raw=" << rec.raw_hex;
    } else {
        for (const auto& f : rec.fields) {
            ss << " " << f.name << "=" << f.value;
        }
    }

    if (rec.cmd_next == -1 || static_cast<u16>(rec.cmd_next) == 0xFFFF) {
        ss << " next=FFFF";
    } else {
        ss << " next=" << rec.cmd_next;
    }

    ss << " ret=" << rec.return_value;
    return ss.str();
}

bool DecodeRecord(const u8* buf, size_t max_len, DecodedRecord& out_rec, std::string& out_error) {
    if (max_len < 8) {
        out_error = "Buffer underflow for command record header (< 8 bytes)";
        return false;
    }

    out_rec.cmd_this = ReadS16(buf);
    out_rec.opcode = ReadU16(buf + 2);
    out_rec.cmd_next = ReadS16(buf + 4);
    out_rec.return_value = ReadS16(buf + 6);
    out_rec.fields.clear();
    out_rec.is_unknown = false;
    out_rec.raw_hex.clear();

    const ScriptOpcodeInfo* info = FindOpcodeInfo(out_rec.opcode);
    if (!info) {
        out_rec.is_unknown = true;
        char name_buf[32];
        snprintf(name_buf, sizeof(name_buf), "UNKNOWN_0x%04X", out_rec.opcode);
        out_rec.opcode_name = name_buf;
        out_rec.record_size = 8;
        if (max_len > 8) {
            out_rec.raw_hex = ToHex(buf + 8, max_len - 8);
            out_rec.record_size = static_cast<u16>(max_len);
        }
        return true;
    }

    out_rec.opcode_name = info->name;
    out_rec.record_size = info->record_size;

    if (max_len < info->record_size) {
        out_error = "Record size truncated in script buffer";
        return false;
    }

    char val_buf[64];
    for (u8 i = 0; i < info->field_count; ++i) {
        const auto& f = info->fields[i];
        if (f.offset + f.size > max_len) {
            out_error = "Field offset exceeds buffer";
            return false;
        }

        std::string val_str;
        switch (f.type) {
            case FIELD_TYPE_U8:
                snprintf(val_buf, sizeof(val_buf), "%u", ReadU8(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_S8:
                snprintf(val_buf, sizeof(val_buf), "%d", ReadS8(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_U16:
                snprintf(val_buf, sizeof(val_buf), "%u", ReadU16(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_S16:
                snprintf(val_buf, sizeof(val_buf), "%d", ReadS16(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_U32:
                snprintf(val_buf, sizeof(val_buf), "%u", ReadU32(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_S32:
                snprintf(val_buf, sizeof(val_buf), "%d", ReadS32(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_HEX16:
                snprintf(val_buf, sizeof(val_buf), "0x%04X", ReadU16(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_HEX32:
                snprintf(val_buf, sizeof(val_buf), "0x%08X", ReadU32(buf + f.offset));
                val_str = val_buf;
                break;
            case FIELD_TYPE_PAD:
                if (f.size == 1) {
                    snprintf(val_buf, sizeof(val_buf), "0x%02X", ReadU8(buf + f.offset));
                } else if (f.size == 2) {
                    snprintf(val_buf, sizeof(val_buf), "0x%04X", ReadU16(buf + f.offset));
                } else if (f.size == 4) {
                    snprintf(val_buf, sizeof(val_buf), "0x%08X", ReadU32(buf + f.offset));
                } else {
                    val_str = "0x" + ToHex(buf + f.offset, f.size);
                    break;
                }
                val_str = val_buf;
                break;
            case FIELD_TYPE_RAW_HEX:
                val_str = ToHex(buf + f.offset, f.size);
                break;
        }
        out_rec.fields.push_back({ f.name, val_str });
    }

    return true;
}

bool EncodeRecord(const DecodedRecord& rec, u8* out_buf, size_t buf_size, std::string& out_error) {
    if (buf_size < rec.record_size) {
        out_error = "Destination buffer too small for record";
        return false;
    }

    memset(out_buf, 0, rec.record_size);
    WriteS16(out_buf, rec.cmd_this);
    WriteU16(out_buf + 2, rec.opcode);
    WriteS16(out_buf + 4, rec.cmd_next);
    WriteS16(out_buf + 6, rec.return_value);

    if (rec.is_unknown) {
        std::vector<u8> raw;
        if (!FromHex(rec.raw_hex, raw)) {
            out_error = "Invalid hex string in raw operand";
            return false;
        }
        size_t copy_len = std::min(raw.size(), buf_size - 8);
        if (copy_len > 0) {
            memcpy(out_buf + 8, raw.data(), copy_len);
        }
        return true;
    }

    const ScriptOpcodeInfo* info = FindOpcodeInfo(rec.opcode);
    if (!info) {
        out_error = "Unknown opcode during encode: " + std::to_string(rec.opcode);
        return false;
    }

    // Match each decoded field
    for (size_t fi = 0; fi < rec.fields.size(); ++fi) {
        const auto& rf = rec.fields[fi];
        const ScriptFieldInfo* matched = nullptr;

        // First attempt positional match if index within count and name matches
        if (fi < info->field_count && (info->fields[fi].name == rf.name || strncmp(info->fields[fi].name, "pad", 3) == 0 && strncmp(rf.name.c_str(), "pad", 3) == 0)) {
            matched = &info->fields[fi];
        } else {
            // By name lookup
            for (u8 j = 0; j < info->field_count; ++j) {
                if (rf.name == info->fields[j].name) {
                    matched = &info->fields[j];
                    break;
                }
            }
        }

        if (!matched) {
            out_error = "Unknown field '" + rf.name + "' for opcode " + info->name;
            return false;
        }

        const std::string& v = rf.value;
        bool is_hex = (v.rfind("0x", 0) == 0 || v.rfind("0X", 0) == 0);

        if (matched->type == FIELD_TYPE_RAW_HEX) {
            std::vector<u8> raw;
            FromHex(v, raw);
            size_t copy_len = std::min(raw.size(), static_cast<size_t>(matched->size));
            memcpy(out_buf + matched->offset, raw.data(), copy_len);
            continue;
        }

        if (is_hex) {
            u64 val = strtoull(v.c_str() + 2, nullptr, 16);
            if (matched->size == 1) {
                WriteU8(out_buf + matched->offset, static_cast<u8>(val));
            } else if (matched->size == 2) {
                WriteU16(out_buf + matched->offset, static_cast<u16>(val));
            } else if (matched->size == 4) {
                WriteU32(out_buf + matched->offset, static_cast<u32>(val));
            } else {
                std::vector<u8> raw;
                FromHex(v.substr(2), raw);
                size_t copy_len = std::min(raw.size(), static_cast<size_t>(matched->size));
                memcpy(out_buf + matched->offset, raw.data(), copy_len);
            }
        } else {
            if (matched->type == FIELD_TYPE_S8 || matched->type == FIELD_TYPE_S16 || matched->type == FIELD_TYPE_S32) {
                s64 val = strtoll(v.c_str(), nullptr, 10);
                if (matched->size == 1) {
                    WriteS8(out_buf + matched->offset, static_cast<s8>(val));
                } else if (matched->size == 2) {
                    WriteS16(out_buf + matched->offset, static_cast<s16>(val));
                } else if (matched->size == 4) {
                    WriteS32(out_buf + matched->offset, static_cast<s32>(val));
                }
            } else {
                u64 val = strtoull(v.c_str(), nullptr, 10);
                if (matched->size == 1) {
                    WriteU8(out_buf + matched->offset, static_cast<u8>(val));
                } else if (matched->size == 2) {
                    WriteU16(out_buf + matched->offset, static_cast<u16>(val));
                } else if (matched->size == 4) {
                    WriteU32(out_buf + matched->offset, static_cast<u32>(val));
                }
            }
        }
    }

    return true;
}

} // namespace gta2
