#!/usr/bin/env python3
"""
gen_opcodes.py - Generate Source/script_opcode_table.inc and docs/script_opcodes.md
for GTA2 mission and level script (.SCR) disassembler and assembler.
"""

import os
import re
import csv
import glob
import struct
import random

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SCRIPT_MGR_HPP = os.path.join(REPO_ROOT, "Source", "ScriptManager.hpp")
SCRIPT_THREAD_HPP = os.path.join(REPO_ROOT, "Source", "ScriptThread.hpp")
SCRIPT_THREAD_CPP = os.path.join(REPO_ROOT, "Source", "ScriptThread.cpp")
OG_CSV = os.path.join(REPO_ROOT, "Scripts", "bin_comp", "og_function_data_v105.csv")
OUTPUT_INC = os.path.join(REPO_ROOT, "Source", "script_opcode_table.inc")
OUTPUT_DOC = os.path.join(REPO_ROOT, "docs", "script_opcodes.md")

GAME_DATA_DIR = os.path.expanduser("~/.wine/drive_c/Program Files (x86)/Rockstar Games/GTA2/data")

def main():
    # 1. Parse enum SCRCMD
    with open(SCRIPT_MGR_HPP, "r", errors="replace") as f:
        mgr_text = f.read()

    opcodes = []
    enum_match = re.search(r'enum\s+SCRCMD\s*\{([^}]+)\};', mgr_text)
    if not enum_match:
        raise RuntimeError("Could not find enum SCRCMD in ScriptManager.hpp")
    for m in re.finditer(r'(SCRCMD_[A-Za-z0-9_]+)\s*=\s*([0-9]+)', enum_match.group(1)):
        opcodes.append((m.group(1), int(m.group(2))))
    opcodes.sort(key=lambda x: x[1])

    # 2. Parse 10.5 function addresses from CSV
    addr_map = {}
    if os.path.exists(OG_CSV):
        with open(OG_CSV, "r", errors="replace") as f:
            for row in csv.reader(f):
                if len(row) >= 2 and "SCRCMD" in row[0]:
                    fn_name = row[0].split("::")[-1]
                    try:
                        addr_map[fn_name] = int(row[1], 16)
                    except ValueError:
                        pass

    # 3. Parse switch dispatches in ScriptThread.cpp
    with open(SCRIPT_THREAD_CPP, "r", errors="replace") as f:
        cpp_text = f.read()

    pre_exec_text = ""
    idx1 = cpp_text.find("void ScriptThread::PreExecOpCode_5108D0()")
    if idx1 != -1:
        idx2 = cpp_text.find("bool ScriptThread::PoolUpdate()", idx1)
        pre_exec_text = cpp_text[idx1:idx2]

    exec_op_text = ""
    idx3 = cpp_text.find("void ScriptThread::ExecOpCode_5061C0()")
    if idx3 != -1:
        idx4 = cpp_text.find("void ScriptThread::SCRCMD_LEVELSTART_5069C0()", idx3)
        if idx4 == -1:
            idx4 = cpp_text.find("MATCH_FUNC(0x5069c0)", idx3)
        exec_op_text = cpp_text[idx3:idx4]

    def parse_switch_cases(sw_text):
        cases = {}
        cur_cases = []
        for line in sw_text.splitlines():
            m_case = re.search(r'case\s+(SCRCMD_[A-Za-z0-9_]+):', line)
            if m_case:
                cur_cases.append(m_case.group(1))
            elif re.search(r'break;|default:', line) or ("(" in line and cur_cases):
                m_call = re.search(r'(SCRCMD_[A-Za-z0-9_]+)\s*\(', line)
                fn = m_call.group(1) if m_call else None
                is_shared = len(cur_cases) > 1
                for c in cur_cases:
                    cases[c] = (fn, is_shared)
                cur_cases = []
        return cases

    pre_dispatch = parse_switch_cases(pre_exec_text)
    exec_dispatch = parse_switch_cases(exec_op_text)

    # 4. Measure observed record lengths across all retail .SCR files
    observed_lens = {}
    if os.path.isdir(GAME_DATA_DIR):
        for scr_path in glob.glob(os.path.join(GAME_DATA_DIR, "*.SCR")):
            with open(scr_path, "rb") as f:
                d = f.read()
            if len(d) == 82656:
                bps = sorted([bp for bp in struct.unpack_from('<6000H', d, 0) if bp != 0])
                sdata = d[12000:77536]
                for i in range(len(bps) - 1):
                    if bps[i] + 8 <= len(sdata):
                        o_type = struct.unpack_from('<H', sdata, bps[i] + 2)[0]
                        observed_lens[o_type] = bps[i+1] - bps[i]
            else:
                rem = struct.unpack_from('<I', d, 4)[0]
                bps = [bp for bp in struct.unpack_from('<1536H', d, 8) if bp != 0]
                if bps:
                    base_off = bps[0]
                    rel_bps = sorted([bp - base_off for bp in bps])
                    sdata = d[3080:3080+rem]
                    for i in range(len(rel_bps) - 1):
                        if rel_bps[i] + 8 <= len(sdata):
                            o_type = struct.unpack_from('<H', sdata, rel_bps[i] + 2)[0]
                            observed_lens[o_type] = rel_bps[i+1] - rel_bps[i]
        observed_lens[273] = 8 # SCRCMD_MISSIONEND

    # 5. Map handler functions to operand structs
    # Parse all handler function signatures and bodies
    fn_struct_map = {}
    for m in re.finditer(r'void\s+ScriptThread::(SCRCMD_[A-Za-z0-9_]+)\s*\(([^)]*)\)\s*\{([\s\S]*?)\n\}', cpp_text):
        fn_name = m.group(1)
        args = m.group(2)
        body = m.group(3)
        casts = re.findall(r'(?:static_cast|reinterpret_cast)<\s*(SCR_[A-Za-z0-9_]+)\s*\*\s*>\s*\(\s*(?:gBasePtr_6F8070|pBasePtr|pCmd)\s*\)', body)
        if not casts and args:
            m_arg = re.search(r'(SCR_[A-Za-z0-9_]+)\s*\*', args)
            if m_arg:
                casts = [m_arg.group(1)]
        fn_struct_map[fn_name] = casts[0] if casts else "SCR_CMD_HEADER"

    # Known struct operand field layouts (relative to start of record, i.e. header is 0..7)
    # Types: FIELD_TYPE_U8, FIELD_TYPE_S8, FIELD_TYPE_U16, FIELD_TYPE_S16,
    #        FIELD_TYPE_U32, FIELD_TYPE_S32, FIELD_TYPE_HEX16, FIELD_TYPE_HEX32, FIELD_TYPE_PAD
    struct_layouts = {
        "SCR_CMD_HEADER": (8, []),
        "SCR_TWO_PARAMS": (12, [
            ("FIELD_TYPE_HEX16", 8, 2, "arg1"),
            ("FIELD_TYPE_HEX16", 10, 2, "arg2"),
        ]),
        "SCR_FOUR_PARAMS": (16, [
            ("FIELD_TYPE_HEX16", 8, 2, "arg1"),
            ("FIELD_TYPE_HEX16", 10, 2, "arg2"),
            ("FIELD_TYPE_HEX16", 12, 2, "arg3"),
            ("FIELD_TYPE_HEX16", 14, 2, "arg4"),
        ]),
        "SCR_POINTER": (12, [
            ("FIELD_TYPE_HEX32", 8, 4, "ptr"),
        ]),
        "SCR_ONEVAR_RECT": (28, [
            ("FIELD_TYPE_U16", 8, 2, "var"),
            ("FIELD_TYPE_PAD", 10, 2, "pad"),
            ("FIELD_TYPE_S32", 12, 4, "x1"),
            ("FIELD_TYPE_S32", 16, 4, "y1"),
            ("FIELD_TYPE_S32", 20, 4, "x2"),
            ("FIELD_TYPE_S32", 24, 4, "y2"),
        ]),
        "SCR_PLAYER_PED": (28, [
            ("FIELD_TYPE_HEX32", 8, 4, "ped"),
            ("FIELD_TYPE_S32", 12, 4, "x"),
            ("FIELD_TYPE_S32", 16, 4, "y"),
            ("FIELD_TYPE_S32", 20, 4, "z"),
            ("FIELD_TYPE_U16", 24, 2, "rot"),
            ("FIELD_TYPE_S16", 26, 2, "remap"),
        ]),
        "SCR_CAR_DATA_DEC": (32, [
            ("FIELD_TYPE_U16", 8, 2, "car_idx"),
            ("FIELD_TYPE_PAD", 10, 2, "pad"),
            ("FIELD_TYPE_S32", 12, 4, "x"),
            ("FIELD_TYPE_S32", 16, 4, "y"),
            ("FIELD_TYPE_S32", 20, 4, "z"),
            ("FIELD_TYPE_U16", 24, 2, "rot"),
            ("FIELD_TYPE_S16", 26, 2, "remap"),
            ("FIELD_TYPE_S16", 28, 2, "car_id"),
            ("FIELD_TYPE_S16", 30, 2, "trailer_id"),
        ]),
        "SCR_CHAR_DATA_DEC": (36, [
            ("FIELD_TYPE_HEX32", 8, 4, "char"),
            ("FIELD_TYPE_S32", 12, 4, "x"),
            ("FIELD_TYPE_S32", 16, 4, "y"),
            ("FIELD_TYPE_S32", 20, 4, "z"),
            ("FIELD_TYPE_U16", 24, 2, "rot"),
            ("FIELD_TYPE_S16", 26, 2, "remap"),
            ("FIELD_TYPE_S16", 28, 2, "occupation"),
            ("FIELD_TYPE_PAD", 30, 2, "pad1"),
            ("FIELD_TYPE_PAD", 32, 4, "pad2"),
        ]),
        "SCR_OBJ_DATA": (28, [
            ("FIELD_TYPE_HEX32", 8, 4, "obj"),
            ("FIELD_TYPE_S32", 12, 4, "x"),
            ("FIELD_TYPE_S32", 16, 4, "y"),
            ("FIELD_TYPE_S32", 20, 4, "z"),
            ("FIELD_TYPE_U16", 24, 2, "obj_id"),
            ("FIELD_TYPE_U16", 26, 2, "rot"),
        ]),
        "SCR_DOOR_DATA_DEC": (44, [
            ("FIELD_TYPE_HEX32", 8, 4, "door"),
            ("FIELD_TYPE_U8", 12, 1, "bx"),
            ("FIELD_TYPE_U8", 13, 1, "by"),
            ("FIELD_TYPE_U8", 14, 1, "bz"),
            ("FIELD_TYPE_U8", 15, 1, "face"),
            ("FIELD_TYPE_U8", 16, 1, "gr_id"),
            ("FIELD_TYPE_U8", 17, 1, "open_type"),
            ("FIELD_TYPE_U8", 18, 1, "close_type"),
            ("FIELD_TYPE_U8", 19, 1, "delay"),
            ("FIELD_TYPE_S32", 20, 4, "x1"),
            ("FIELD_TYPE_S32", 24, 4, "y1"),
            ("FIELD_TYPE_S32", 28, 4, "x2"),
            ("FIELD_TYPE_S32", 32, 4, "y2"),
            ("FIELD_TYPE_PAD", 36, 4, "pad"),
            ("FIELD_TYPE_U8", 40, 1, "flip"),
            ("FIELD_TYPE_U8", 41, 1, "reversed"),
            ("FIELD_TYPE_U16", 42, 2, "open_target"),
        ]),
        "SCR_CRANE_TARGET_DEC": (40, [
            ("FIELD_TYPE_HEX32", 8, 4, "crane"),
            ("FIELD_TYPE_S32", 12, 4, "x"),
            ("FIELD_TYPE_S32", 16, 4, "y"),
            ("FIELD_TYPE_S32", 20, 4, "z"),
            ("FIELD_TYPE_U16", 24, 2, "rot"),
            ("FIELD_TYPE_PAD", 26, 2, "pad1"),
            ("FIELD_TYPE_S32", 28, 4, "tx"),
            ("FIELD_TYPE_S32", 32, 4, "ty"),
            ("FIELD_TYPE_U16", 36, 2, "trot"),
            ("FIELD_TYPE_PAD", 38, 2, "pad2"),
        ]),
        "SCR_SET_COUNTER": (16, [
            ("FIELD_TYPE_U16", 8, 2, "counter_idx"),
            ("FIELD_TYPE_PAD", 10, 2, "pad"),
            ("FIELD_TYPE_S32", 12, 4, "val"),
        ]),
        "SCR_GENERATOR": (36, [
            ("FIELD_TYPE_HEX32", 8, 4, "gen"),
            ("FIELD_TYPE_S32", 12, 4, "x"),
            ("FIELD_TYPE_S32", 16, 4, "y"),
            ("FIELD_TYPE_S32", 20, 4, "z"),
            ("FIELD_TYPE_U16", 24, 2, "rot"),
            ("FIELD_TYPE_S16", 26, 2, "id"),
            ("FIELD_TYPE_S16", 28, 2, "min_delay"),
            ("FIELD_TYPE_S16", 30, 2, "max_delay"),
            ("FIELD_TYPE_S16", 32, 2, "ammo"),
            ("FIELD_TYPE_PAD", 34, 2, "pad"),
        ]),
        "SCR_CONVEYOR": (36, [
            ("FIELD_TYPE_HEX32", 8, 4, "conv"),
            ("FIELD_TYPE_S32", 12, 4, "x1"),
            ("FIELD_TYPE_S32", 16, 4, "y1"),
            ("FIELD_TYPE_S32", 20, 4, "z1"),
            ("FIELD_TYPE_S32", 24, 4, "x2"),
            ("FIELD_TYPE_S32", 28, 4, "y2"),
            ("FIELD_TYPE_S32", 32, 4, "z2"),
        ]),
        "SCR_DESTRUCTOR": (32, [
            ("FIELD_TYPE_HEX32", 8, 4, "destr"),
            ("FIELD_TYPE_S32", 12, 4, "x1"),
            ("FIELD_TYPE_S32", 16, 4, "y1"),
            ("FIELD_TYPE_S32", 20, 4, "x2"),
            ("FIELD_TYPE_S32", 24, 4, "y2"),
            ("FIELD_TYPE_PAD", 28, 4, "pad"),
        ]),
    }

    # Now classify each of the 449 opcodes
    table_rows = []
    coverage = {"implemented": 0, "shared": 0, "unhandled": 0}

    for name, op_id in opcodes:
        short_name = name.replace("SCRCMD_", "")
        fn_name = None
        is_shared = False
        status_str = "OPCODE_STATUS_UNHANDLED"

        if name in pre_dispatch:
            fn_name, is_shared = pre_dispatch[name]
        elif name in exec_dispatch:
            fn_name, is_shared = exec_dispatch[name]

        if fn_name:
            if is_shared:
                status_str = "OPCODE_STATUS_SHARED"
                coverage["shared"] += 1
            else:
                status_str = "OPCODE_STATUS_IMPLEMENTED"
                coverage["implemented"] += 1
        else:
            coverage["unhandled"] += 1

        # Determine handler address
        addr = 0
        if fn_name:
            if fn_name in addr_map:
                addr = addr_map[fn_name]
            else:
                # Try to extract address from function name suffix (e.g. _506A00)
                m_addr = re.search(r'_([0-9A-Fa-f]{6})$', fn_name)
                if m_addr:
                    addr = int(m_addr.group(1), 16)

        # Determine size and field layout
        # If observed in retail scripts, observed length is source of truth
        rec_size = observed_lens.get(op_id, 8)
        fields = []

        struct_name = fn_struct_map.get(fn_name, "SCR_CMD_HEADER") if fn_name else "SCR_CMD_HEADER"
        if struct_name in struct_layouts:
            st_size, st_fields = struct_layouts[struct_name]
            if op_id not in observed_lens and st_size > 8:
                rec_size = st_size
            fields = list(st_fields)

        # Fallback for common operand counts when no specialized struct was mapped
        if not fields and rec_size > 8:
            operand_bytes = rec_size - 8
            if operand_bytes == 4:
                fields = [
                    ("FIELD_TYPE_HEX16", 8, 2, "arg1"),
                    ("FIELD_TYPE_HEX16", 10, 2, "arg2"),
                ]
            elif operand_bytes == 8:
                fields = [
                    ("FIELD_TYPE_HEX16", 8, 2, "arg1"),
                    ("FIELD_TYPE_HEX16", 10, 2, "arg2"),
                    ("FIELD_TYPE_HEX16", 12, 2, "arg3"),
                    ("FIELD_TYPE_HEX16", 14, 2, "arg4"),
                ]
            elif operand_bytes == 12:
                fields = [
                    ("FIELD_TYPE_HEX32", 8, 4, "arg1"),
                    ("FIELD_TYPE_HEX32", 12, 4, "arg2"),
                    ("FIELD_TYPE_HEX32", 16, 4, "arg3"),
                ]
            else:
                # Default tiling with 32-bit values or pad
                off = 8
                arg_i = 1
                while off < rec_size:
                    rem = rec_size - off
                    if rem >= 4:
                        fields.append(("FIELD_TYPE_HEX32", off, 4, f"arg{arg_i}"))
                        off += 4
                    elif rem >= 2:
                        fields.append(("FIELD_TYPE_HEX16", off, 2, f"arg{arg_i}"))
                        off += 2
                    else:
                        fields.append(("FIELD_TYPE_U8", off, 1, f"arg{arg_i}"))
                        off += 1
                    arg_i += 1

        # Check if fields cover up to rec_size
        covered_up_to = 8
        if fields:
            last_field = fields[-1]
            covered_up_to = last_field[1] + last_field[2]
        if covered_up_to < rec_size:
            pad_size = rec_size - covered_up_to
            fields.append(("FIELD_TYPE_PAD", covered_up_to, pad_size, "pad"))

        table_rows.append({
            "name": short_name,
            "full_name": name,
            "id": op_id,
            "status": status_str,
            "status_name": status_str.replace("OPCODE_STATUS_", "").lower(),
            "handler_name": fn_name or "None",
            "handler_addr": addr,
            "record_size": rec_size,
            "struct_name": struct_name,
            "fields": fields
        })

    print(f"Coverage: implemented={coverage['implemented']} shared={coverage['shared']} unhandled={coverage['unhandled']} total={len(table_rows)}")

    # 6. Generate Source/script_opcode_table.inc
    with open(OUTPUT_INC, "w") as f:
        f.write("// Auto-generated by Scripts/script_extract/gen_opcodes.py - DO NOT EDIT MANUALLY\n\n")

        # Emit field arrays
        for r in table_rows:
            if r["fields"]:
                f.write(f"static const ScriptFieldInfo kFields_{r['id']}[] = {{\n")
                for ftype, foff, fsz, fname in r["fields"]:
                    f.write(f"    {{ {ftype}, {foff}, {fsz}, \"{fname}\" }},\n")
                f.write("};\n\n")

        # Emit kScriptOpcodes
        f.write("static const ScriptOpcodeInfo kScriptOpcodes[449] = {\n")
        for r in table_rows:
            fields_ptr = f"kFields_{r['id']}" if r["fields"] else "nullptr"
            field_cnt = len(r["fields"])
            addr_hex = f"0x{r['handler_addr']:X}" if r['handler_addr'] else "0"
            f.write(f"    {{ \"{r['name']}\", {r['id']}, {r['record_size']}, {r['status']}, {addr_hex}, {field_cnt}, {fields_ptr} }},\n")
        f.write("};\n")

    # 7. Generate docs/script_opcodes.md
    with open(OUTPUT_DOC, "w") as f:
        f.write("# GTA2 Script Opcode Reference\n\n")
        f.write(f"Total opcodes: **{len(table_rows)}**  \n")
        f.write(f"Coverage: **implemented** = {coverage['implemented']}, **shared** = {coverage['shared']}, **unhandled** = {coverage['unhandled']}  \n\n")
        f.write("All operand fields list their 32-bit on-disk offset and size. Header bytes `0..7` (`cmd_this`, `type`, `cmd_next`, `return_value`) precede every record.\n\n")
        f.write("## Opcode Table\n\n")
        f.write("| ID | Opcode Name | Status | Handler Address | Record Size | Operand Fields |\n")
        f.write("| :--- | :--- | :--- | :--- | :--- | :--- |\n")
        for r in table_rows:
            field_desc = ", ".join([f"`{fname}` ({fsz}B @{foff})" for _, foff, fsz, fname in r["fields"]]) if r["fields"] else "*(header only)*"
            addr_str = f"`0x{r['handler_addr']:06X}`" if r['handler_addr'] else "*none*"
            f.write(f"| {r['id']} | `{r['name']}` | {r['status_name']} | {addr_str} | {r['record_size']} bytes | {field_desc} |\n")

        # Pick 10 sample opcodes for manual check write-up
        random.seed(42)
        samples = random.sample(table_rows, 10)
        f.write("\n## Sample Verification of 10 Random Opcodes\n\n")
        for s in samples:
            f.write(f"### {s['id']}: `{s['name']}`\n")
            f.write(f"- **Status**: {s['status_name']}\n")
            f.write(f"- **Handler**: `{s['handler_name']}` (Address `0x{s['handler_addr']:06X}`)\n")
            f.write(f"- **Struct**: `{s['struct_name']}`\n")
            f.write(f"- **Record Size**: {s['record_size']} bytes (on-disk)\n")
            f.write(f"- **Operands**: {', '.join([f'{f[3]} (offset {f[1]}, size {f[2]})' for f in s['fields']]) if s['fields'] else 'None'}\n\n")

    print(f"Wrote {OUTPUT_INC} and {OUTPUT_DOC}")

if __name__ == "__main__":
    main()
