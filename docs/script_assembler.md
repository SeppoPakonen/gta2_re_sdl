# GTA2 Script Assembler Specification & Validation Report

This document details the `.scrasm` assembly syntax, the validation rules implemented in the `gta2 --assemble-script` tool, and the validation results of the byte-exact round-trip verification across all retail GTA2 `.SCR` script files.

---

## 1. Syntax & Grammar

A `.scrasm` file is a plain-text representation of a GTA2 binary script file.

### 1.1 Directives
- **Comments & Shebang**: Lines starting with `#!`, `#`, `;`, or `//` are treated as comments. An optional shebang (e.g. `#!/usr/bin/env gta2`) may precede the header line.
- **Header**: `.scrasm 1`
  - Must be the first non-empty, non-comment directive.
- **Layout**: `.layout <A|B>`
  - Specifies Layout A (full-level, fixed 82,656 bytes) or Layout B (mission script, variable size). Must appear before any `.bp` or `.rec` directives.
- **Mission Parameters (Layout B only)**:
  - `.base <idx>`: Base index in the global base pointer table.
  - `.start <cmd>`: Starting command index for mission execution.
  - `.base_offset <val>`: Base byte offset into global script data.
- **Base Pointer**: `.baseptr <idx> @<offset>` (or `.bp <idx> @<offset>`)
  - Associates base pointer index `<idx>` with script data offset `<offset>`.
  - For Layout A, `<offset>` is relative to the start of script data (`0..65535`).
  - For Layout B, `<offset>` is relative to the mission remainder segment.
  - Emitted as `.baseptr` by default to prevent UNIX `libmagic`/`file` from falsely identifying `.scrasm` as `troff` input (`.bp` is the troff break-page request).
- **Command Record**: `.rec <idx> <OPCODE> [field=val ...] next=<next> ret=<ret>`
  - Defines command record `<idx>`.
  - `<OPCODE>` is a named opcode (e.g. `CREATE_THREAD`, `CHAR_DEC`) or an unknown opcode formatted as `UNKNOWN_0xNNNN raw=<hex>`.
  - Field values are formatted as decimal integers or hex literals (`0x...`).
  - `next`: Index of next sequential command, or `FFFF` for thread termination.
  - `ret`: Return / WHILE_EXEC flag value.
- **Raw Bytes**: `.bytes @<offset> <hex...>`
  - Raw byte sequence at script data offset `<offset>` (e.g., alignment gaps or unmapped data).
- **String Table (Layout A only)**: `.strtab <table_size> <hex...>`
  - Emits the 2-byte string table size indicator followed by the 5,118 raw string table entry bytes.

---

## 2. Validation & Error Handling

The assembler performs comprehensive validation and reports failures with the source filename and line number:
1. **Header Validation**: Rejects any file whose first directive is not `.scrasm 1`.
2. **Duplicate Base Pointers**: Rejects duplicate `.bp` indices (`<file>:<line>: error: duplicate base pointer index <idx>`).
3. **Unknown Opcode**: Rejects unrecognized opcode names (`<file>:<line>: error: unknown opcode '<OPCODE>'`).
4. **Missing Operands**: Rejects records missing any expected field (`<file>:<line>: error: missing field '<field>' for opcode '<OPCODE>'`).
5. **Overlapping Writes**: Rejects overlapping byte writes when byte values clash (`<file>:<line>: error: overlapping write at byte offset <off>`).
6. **Coverage Check**: Verifies that 100% of the target binary file size is populated with no unwritten bytes (`<file>: error: uncovered byte at offset <off>`).
7. **Directory Protection**: Refuses to write output into the game data directory (`Error: Assembler refuses to write into the game data directory`).

---

## 3. Round-Trip Verification Results

The round-trip verification suite was executed across all uppercase `.SCR` files in the retail game data directory:

- **Total scripts checked**: 103
- **Total scripts successfully disassembled**: 103
- **Total scripts successfully assembled**: 103
- **SHA-256 byte-exact matches**: 103
- **Failures / mismatches**: 0

All 103 files achieved 100% byte-for-byte fidelity against their original binary files.
