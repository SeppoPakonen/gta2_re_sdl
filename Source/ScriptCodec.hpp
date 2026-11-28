#pragma once

#include "types.hpp"
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>

namespace gta2 {

enum ScriptFieldType : u8 {
    FIELD_TYPE_U8,
    FIELD_TYPE_S8,
    FIELD_TYPE_U16,
    FIELD_TYPE_S16,
    FIELD_TYPE_U32,
    FIELD_TYPE_S32,
    FIELD_TYPE_HEX16,
    FIELD_TYPE_HEX32,
    FIELD_TYPE_PAD,
    FIELD_TYPE_RAW_HEX,
};

enum ScriptOpcodeStatus : u8 {
    OPCODE_STATUS_IMPLEMENTED,
    OPCODE_STATUS_SHARED,
    OPCODE_STATUS_UNHANDLED,
};

struct ScriptFieldInfo {
    ScriptFieldType type;
    u16 offset;
    u16 size;
    const char* name;
};

struct ScriptOpcodeInfo {
    const char* name;
    u16 opcode;
    u16 record_size;
    ScriptOpcodeStatus status;
    u32 handler_addr;
    u8 field_count;
    const ScriptFieldInfo* fields;
};

// Little-endian binary helpers
inline u8 ReadU8(const u8* buf) { return *buf; }
inline s8 ReadS8(const u8* buf) { return static_cast<s8>(*buf); }
inline u16 ReadU16(const u8* buf) {
    return static_cast<u16>(buf[0]) | (static_cast<u16>(buf[1]) << 8);
}
inline s16 ReadS16(const u8* buf) {
    return static_cast<s16>(ReadU16(buf));
}
inline u32 ReadU32(const u8* buf) {
    return static_cast<u32>(buf[0]) |
           (static_cast<u32>(buf[1]) << 8) |
           (static_cast<u32>(buf[2]) << 16) |
           (static_cast<u32>(buf[3]) << 24);
}
inline s32 ReadS32(const u8* buf) {
    return static_cast<s32>(ReadU32(buf));
}

inline void WriteU8(u8* buf, u8 val) { *buf = val; }
inline void WriteS8(u8* buf, s8 val) { *buf = static_cast<u8>(val); }
inline void WriteU16(u8* buf, u16 val) {
    buf[0] = static_cast<u8>(val & 0xFF);
    buf[1] = static_cast<u8>((val >> 8) & 0xFF);
}
inline void WriteS16(u8* buf, s16 val) {
    WriteU16(buf, static_cast<u16>(val));
}
inline void WriteU32(u8* buf, u32 val) {
    buf[0] = static_cast<u8>(val & 0xFF);
    buf[1] = static_cast<u8>((val >> 8) & 0xFF);
    buf[2] = static_cast<u8>((val >> 16) & 0xFF);
    buf[3] = static_cast<u8>((val >> 24) & 0xFF);
}
inline void WriteS32(u8* buf, s32 val) {
    WriteU32(buf, static_cast<u32>(val));
}

// Opcode table lookups
const ScriptOpcodeInfo* FindOpcodeInfo(u16 opcode);
const ScriptOpcodeInfo* FindOpcodeInfoByName(const char* name);

struct DecodedField {
    std::string name;
    std::string value;
};

struct DecodedRecord {
    s16 cmd_this = 0;
    u16 opcode = 0;
    std::string opcode_name;
    s16 cmd_next = 0;
    s16 return_value = 0;
    u16 record_size = 8;
    bool is_unknown = false;
    std::string raw_hex;
    std::vector<DecodedField> fields;
};

// Formats a record to .scrasm text line
std::string FormatRecord(const DecodedRecord& rec);

// Decodes a command record from raw bytecode buffer
bool DecodeRecord(const u8* buf, size_t max_len, DecodedRecord& out_rec, std::string& out_error);

// Encodes a command record from decoded fields back into bytecode buffer
bool EncodeRecord(const DecodedRecord& rec, u8* out_buf, size_t buf_size, std::string& out_error);

} // namespace gta2
