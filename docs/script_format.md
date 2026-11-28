# GTA2 Script (.SCR) Binary Format Specification

This document specifies the on-disk binary format of Grand Theft Auto 2 mission and level script (`.SCR`) files. All integer fields are stored in little-endian format.

Citations reference source files and line numbers in the reverse-engineered codebase (`Source/`).

---

## 1. File Layouts

GTA2 scripts exist in two distinct binary layouts:
- **Layout A (Full-Level Scripts)**: Fixed size of 82,656 bytes. Loaded by `ScriptManager::Load_512330` ([ScriptManager.cpp:589-610](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L589-L610)). Examples include `ste.SCR`, `wil.SCR`.
- **Layout B (Mission Scripts)**: Variable size (`8 + 3072 + remainder` bytes). Loaded by `ScriptManager::LoadMissionScript_512400` ([ScriptManager.cpp:613-644](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L613-L644)). Examples include `bil_rh1.SCR`, `bil_ke1.SCR`.

### 1.1 Layout A: Full-Level Script (82,656 bytes)

| File Offset | Size (Bytes) | Field / Content | Type / Description | Source Citation |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `12000` | `base_pointers` | `u16[6000]`: Array of base pointers into script data. | [ScriptManager.cpp:597](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L597), [ScriptManager.hpp:677](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.hpp#L677) |
| `12000` | `65536` | `script_data` | `u8[65536]`: Command records and raw bytecode. | [ScriptManager.cpp:599](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L599), [ScriptManager.hpp:678](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.hpp#L678) |
| `77536` | `2` | `string_table_size`| `u16`: Total byte length of active string table entries. | [ScriptManager.cpp:602](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L602) |
| `77538` | `5118` | `string_table_data`| `u8[5118]`: Packed string table entry pool. | [ScriptManager.cpp:604](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L604), [ScriptManager.hpp:679](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.hpp#L679) |

Total file size: `12000 + 65536 + 2 + 5118 = 82656` bytes.

### 1.2 Layout B: Mission Script (Variable Size)

| File Offset | Size (Bytes) | Field / Content | Type / Description | Source Citation |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `2` | `base_ptr_idx` | `u16`: Starting index into global `base_pointers` table. | [ScriptManager.cpp:623](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L623) |
| `2` | `2` | `start_cmd` | `u16`: Command index of mission thread entry point. | [ScriptManager.cpp:624](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L624) |
| `4` | `4` | `remainder` | `u32`: Length in bytes of the script data segment. | [ScriptManager.cpp:625](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L625) |
| `8` | `3072` | `base_pointer_slice`| `u16[1536]`: Slice copied into `field_46C_base_pointers[base_ptr_idx]`. | [ScriptManager.cpp:626](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L626) |
| `3080` | `remainder` | `script_data` | `u8[remainder]`: Script command records for this mission. | [ScriptManager.cpp:627](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L627) |

Total file size: `8 + 3072 + remainder` bytes.

---

## 2. Command Record Header (`SCR_CMD_HEADER`)

Every command record starts with an 8-byte header, defined in [ScriptThread.hpp:23-29](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptThread.hpp#L23-L29):

```cpp
struct SCR_CMD_HEADER {
    s16 field_0_cmd_this;      // Index of this command in the base pointer table
    u16 field_2_type;          // Opcode identifier (enum SCRCMD, values 0..449)
    s16 field_4_cmd_next;      // Index of next sequential command; 0xFFFF terminates thread
    s16 field_6_return_value;  // Execution flag: 1 indicates inside WHILE_EXEC block
};
```

### Field Definitions:
- `field_0_cmd_this`: 16-bit signed integer. The index of this command. Matches the index in the base pointer table: `base_pointers[cmd_this]` gives the byte offset to this record.
- `field_2_type`: 16-bit unsigned integer. The opcode id from `enum SCRCMD` ([ScriptManager.hpp:36-486](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.hpp#L36-L486)). Dispatched by `ScriptThread::PreExecOpCode_5108D0` ([ScriptThread.cpp:6954](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptThread.cpp#L6954)).
- `field_4_cmd_next`: 16-bit signed integer. Index of the next command to execute. When `field_4_cmd_next == -1` (or `0xFFFF` unsigned), the script thread reaches its terminator and stops ([ScriptThread.cpp:503620](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptThread.cpp#L7700)).
- `field_6_return_value`: 16-bit signed integer. Evaluated by `ScriptThread::PoolUpdate` ([ScriptThread.cpp:7700-7760](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptThread.cpp#L7700-L7760)). Value `1` flags a command inside a `WHILE_EXEC` loop block.

Following this 8-byte header are opcode-specific operand fields.

---

## 3. Base Pointer Resolution Rule

In both layouts, command record lookup is indirect:
- `base_pointers` is an array of 16-bit byte offsets into `field_334C_script_data`.
- If `base_pointers[idx] == 0`, the slot is empty (no record exists at index `idx`).
- If `base_pointers[idx] != 0`, the command record is located at `&script_data[base_pointers[idx]]` ([ScriptManager.cpp:689-693](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L689-L693)).
- For Layout B mission files, the slice in the file contains global byte offsets into `script_data` where the mission is loaded. The offset within the file's mission script data segment is given by `base_pointers[idx] - base_pointers[base_ptr_idx]`.

---

## 4. String Table Specification

Layout A contains a string table located after the script data:
- Offset: `77536` (`0x12EF0`).
- Total table size indicator: `u16 tableSize` at offset 77536 ([ScriptManager.cpp:602](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L602)).
- Followed by 5,118 bytes of entry data at offset 77538 ([ScriptManager.cpp:604](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L604)).

Each string entry is defined with `#pragma pack(1)` in [ScriptManager.hpp:14-27](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.hpp#L14-L27):
```cpp
#pragma pack(push, 1)
struct str_table_entry {
    s16 field_0_str_id;      // Unique string / resource identifier
    s16 field_2_zone_idx;    // Zone index, resolved via Map::FindZoneIdxByName
    s16 field_4_type;        // Type flags (e.g., 21 indicates mission script reference)
    s16 field_6_padding;     // Unused 16-bit padding
    u8  field_8_length;      // Length of null-terminated string following header
    // Followed immediately by: char name[field_8_length] (including null terminator)
};
#pragma pack(pop)
```

Entry stride rule ([ScriptManager.cpp:531, 557](file:///home/sblo/SeppoPakonen/gta2_re_sdl/Source/ScriptManager.cpp#L531)):
- Entry byte length = `field_8_length + 9` bytes.
- Total bytes read in loop must equal `tableSize`. The remaining bytes up to 5,118 are trailing padding.

---

## 5. Verification Against Real Retail Files

Validation results from retail GTA2 script files:

| File | Layout | Total Size | Non-Zero Base Pointers | Record Count | Notes |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `ste.SCR` | Layout A | 82,656 bytes | 1,490 | 1,490 | `tableSize = 898`, valid records start at offset 8 |
| `wil.SCR` | Layout A | 82,656 bytes | 1,266 | 1,266 | `tableSize = 1608`, valid records start at offset 8 |
| `bil_rh1.SCR` | Layout B | 7,440 bytes | 334 | 334 | `base_idx = 1129`, `start_cmd = 1500`, `remainder = 4360` |

### Python Parser Verification Snippet

The following snippet parses and verifies the Layout B header fields of `bil_rh1.SCR`:

```python
import struct
import sys

def parse_layout_b_header(path):
    with open(path, "rb") as f:
        data = f.read()
    base_idx, start_cmd, rem = struct.unpack_from("<HHI", data, 0)
    print(f"base_idx={base_idx}, start_cmd={start_cmd}, remainder={rem}, file_size={len(data)}")
    assert len(data) == 8 + 3072 + rem, "File size mismatch!"

if __name__ == "__main__":
    parse_layout_b_header(sys.argv[1])
```

Verification command:
```bash
python3 -I -c "import struct,sys; d=open(sys.argv[1],'rb').read(); print(struct.unpack_from('<HHI',d,0), len(d))" \
  "$HOME/.wine/drive_c/Program Files (x86)/Rockstar Games/GTA2/data/bil_rh1.SCR"
# Expected output: (1129, 1500, 4360) 7440
```

---

## 6. Open Questions

1. **Multiplayer Scripts (`MP*.SCR`, `res-*p.SCR`)**: These files share the `.SCR` extension but have sizes not matching 82,656. Investigation will determine whether they strictly adhere to Layout B or have slight variants.
2. **Alignment & Padding between records**: Certain command structures have unaligned trailing bytes before the next base pointer target; the disassembler must preserve these as raw `.bytes` or `pad` fields to guarantee byte-exact round trips.
3. **Runtime Object Pointers**: Several operand structures embed a 32-bit `ScriptRuntimePtr` (e.g. `Ped*`, `Car_Unk*`) which is initialized to null on disk but overwritten with 64-bit pointers in modern memory.
