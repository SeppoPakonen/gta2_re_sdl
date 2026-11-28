# GTA2 Script Opcode Reference

Total opcodes: **449**  
Coverage: **implemented** = 169, **shared** = 193, **unhandled** = 87  

All operand fields list their 32-bit on-disk offset and size. Header bytes `0..7` (`cmd_this`, `type`, `cmd_next`, `return_value`) precede every record.

## Opcode Table

| ID | Opcode Name | Status | Handler Address | Record Size | Operand Fields |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 0 | `0` | unhandled | *none* | 8 bytes | *(header only)* |
| 1 | `1` | unhandled | *none* | 8 bytes | *(header only)* |
| 2 | `2` | unhandled | *none* | 8 bytes | *(header only)* |
| 3 | `3` | unhandled | *none* | 8 bytes | *(header only)* |
| 4 | `4` | unhandled | *none* | 8 bytes | *(header only)* |
| 5 | `PLAYER_PED` | implemented | `0x503A20` | 28 bytes | `ped` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26) |
| 6 | `CHAR_DEC` | unhandled | *none* | 36 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28), `arg7` (4B @32) |
| 7 | `CHAR_DECSET_2D` | shared | `0x503FB0` | 36 bytes | `char` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `occupation` (2B @28), `pad1` (2B @30), `pad2` (4B @32) |
| 8 | `CHAR_DECSET_3D` | shared | `0x503FB0` | 36 bytes | `char` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `occupation` (2B @28), `pad1` (2B @30), `pad2` (4B @32) |
| 9 | `CAR_DEC` | unhandled | *none* | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 10 | `CAR_DECSET_2D` | shared | `0x503BC0` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 11 | `CAR_DECSET_3D` | shared | `0x503BC0` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 12 | `CAR_DECSET_2D_STR` | shared | `0x503BC0` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 13 | `CAR_DECSET_3D_STR` | shared | `0x503BC0` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 14 | `OBJ_DEC` | unhandled | *none* | 28 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24) |
| 15 | `OBJ_DECSET_2D` | shared | `0x503680` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 16 | `OBJ_DECSET_3D` | shared | `0x503680` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 17 | `OBJ_DECSET_2D_INT` | shared | `0x5038D0` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 18 | `OBJ_DECSET_3D_INT` | shared | `0x5038D0` | 32 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26), `pad` (4B @28) |
| 19 | `OBJ_DECSET_2D_STR` | shared | `0x5038D0` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 20 | `OBJ_DECSET_3D_STR` | shared | `0x5038D0` | 32 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26), `pad` (4B @28) |
| 21 | `COUNTER` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 22 | `COUNTER_SET` | unhandled | *none* | 8 bytes | *(header only)* |
| 23 | `ARROW_DEC` | implemented | `0x5041B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 24 | `THREAD_ID` | unhandled | *none* | 8 bytes | *(header only)* |
| 25 | `CONVEYOR_DEC` | unhandled | *none* | 8 bytes | *(header only)* |
| 26 | `CONVEYOR_DECSET1` | shared | `0x5043A0` | 36 bytes | `conv` (4B @8), `x1` (4B @12), `y1` (4B @16), `z1` (4B @20), `x2` (4B @24), `y2` (4B @28), `z2` (4B @32) |
| 27 | `CONVEYOR_DECSET2` | shared | `0x5043A0` | 36 bytes | `conv` (4B @8), `x1` (4B @12), `y1` (4B @16), `z1` (4B @20), `x2` (4B @24), `y2` (4B @28), `z2` (4B @32) |
| 28 | `GENERATOR_DEC` | unhandled | *none* | 8 bytes | *(header only)* |
| 29 | `GENERATOR_DECSET1` | shared | `0x504420` | 36 bytes | `gen` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `id` (2B @26), `min_delay` (2B @28), `max_delay` (2B @30), `ammo` (2B @32), `pad` (2B @34) |
| 30 | `GENERATOR_DECSET2` | shared | `0x504420` | 36 bytes | `gen` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `id` (2B @26), `min_delay` (2B @28), `max_delay` (2B @30), `ammo` (2B @32), `pad` (2B @34) |
| 31 | `GENERATOR_DECSET3` | shared | `0x504420` | 36 bytes | `gen` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `id` (2B @26), `min_delay` (2B @28), `max_delay` (2B @30), `ammo` (2B @32), `pad` (2B @34) |
| 32 | `GENERATOR_DECSET4` | shared | `0x504420` | 36 bytes | `gen` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `id` (2B @26), `min_delay` (2B @28), `max_delay` (2B @30), `ammo` (2B @32), `pad` (2B @34) |
| 33 | `DESTRUCTOR_DEC` | unhandled | *none* | 8 bytes | *(header only)* |
| 34 | `DESTRUCTOR_DECSET1` | shared | `0x504530` | 32 bytes | `destr` (4B @8), `x1` (4B @12), `y1` (4B @16), `x2` (4B @20), `y2` (4B @24), `pad` (4B @28) |
| 35 | `DESTRUCTOR_DECSET2` | shared | `0x504530` | 32 bytes | `destr` (4B @8), `x1` (4B @12), `y1` (4B @16), `x2` (4B @20), `y2` (4B @24), `pad` (4B @28) |
| 36 | `CRANE_DEC` | unhandled | *none* | 8 bytes | *(header only)* |
| 37 | `CRANE_BASIC_DEC` | shared | `0x5041C0` | 40 bytes | `crane` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `pad1` (2B @26), `tx` (4B @28), `ty` (4B @32), `trot` (2B @36), `pad2` (2B @38) |
| 38 | `CRANE_TARGET_DEC` | shared | `0x5041C0` | 40 bytes | `crane` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `pad1` (2B @26), `tx` (4B @28), `ty` (4B @32), `trot` (2B @36), `pad2` (2B @38) |
| 39 | `CRANE2TARGET_DEC` | shared | `0x5041C0` | 28 bytes | `crane` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `pad1` (2B @26), `tx` (4B @28), `ty` (4B @32), `trot` (2B @36), `pad2` (2B @38) |
| 40 | `CRUSHER_BASIC` | implemented | `0x5045A0` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 41 | `CREATE_CHAR_2D` | shared | `0x509730` | 32 bytes | `char` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `occupation` (2B @28), `pad1` (2B @30), `pad2` (4B @32) |
| 42 | `CREATE_CHAR_3D` | shared | `0x509730` | 32 bytes | `char` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `occupation` (2B @28), `pad1` (2B @30), `pad2` (4B @32) |
| 43 | `CREATE_CAR_2D` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 44 | `CREATE_CAR_3D` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 45 | `CREATE_CAR_2D_STR` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 46 | `CREATE_CAR_3D_STR` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 47 | `CREATE_OBJ_2D` | shared | `0x507CE0` | 32 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26), `pad` (4B @28) |
| 48 | `CREATE_OBJ_3D` | shared | `0x507CE0` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 49 | `CREATE_OBJ_3D_INT` | shared | `0x507CE0` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 50 | `CREATE_OBJ_2D_INT` | shared | `0x507CE0` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 51 | `CREATE_OBJ_3D_STR` | shared | `0x507CE0` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 52 | `CREATE_OBJ_2D_STR` | shared | `0x507CE0` | 28 bytes | `obj` (4B @8), `x` (4B @12), `y` (4B @16), `z` (4B @20), `obj_id` (2B @24), `rot` (2B @26) |
| 53 | `CREATE_CONVEYOR_2D` | unhandled | *none* | 8 bytes | *(header only)* |
| 54 | `CREATE_CONVEYOR_3D` | unhandled | *none* | 8 bytes | *(header only)* |
| 55 | `CREATE_GENERATOR_2D` | unhandled | *none* | 8 bytes | *(header only)* |
| 56 | `CREATE_GENERATOR_3D` | unhandled | *none* | 8 bytes | *(header only)* |
| 57 | `CREATE_DESTRUCTOR_2D` | unhandled | *none* | 8 bytes | *(header only)* |
| 58 | `CREATE_DESTRUCTOR_3D` | unhandled | *none* | 8 bytes | *(header only)* |
| 59 | `LEVELSTART` | implemented | `0x5069C0` | 8 bytes | *(header only)* |
| 60 | `LEVELEND` | implemented | `0x5069F0` | 8 bytes | *(header only)* |
| 61 | `CREATE_THREAD` | implemented | `0x506A00` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 62 | `STOP_THREAD` | implemented | `0x506A60` | 8 bytes | *(header only)* |
| 63 | `START_EXEC` | implemented | `0x5078D0` | 8 bytes | *(header only)* |
| 64 | `STOP_EXEC` | implemented | `0x5079A0` | 8 bytes | *(header only)* |
| 65 | `FOR_LOOP` | unhandled | *none* | 8 bytes | *(header only)* |
| 66 | `DO_WHILE` | unhandled | *none* | 8 bytes | *(header only)* |
| 67 | `FUNCTION` | unhandled | *none* | 8 bytes | *(header only)* |
| 68 | `RETURN` | shared | `0x506B80` | 8 bytes | *(header only)* |
| 69 | `WHILE` | unhandled | *none* | 8 bytes | *(header only)* |
| 70 | `WHILE_EXEC` | unhandled | *none* | 8 bytes | *(header only)* |
| 71 | `NOT` | implemented | `0x507750` | 8 bytes | *(header only)* |
| 72 | `AND` | unhandled | *none* | 8 bytes | *(header only)* |
| 73 | `OR` | unhandled | *none* | 8 bytes | *(header only)* |
| 74 | `IF` | unhandled | *none* | 8 bytes | *(header only)* |
| 75 | `THEN` | unhandled | *none* | 8 bytes | *(header only)* |
| 76 | `ELSE` | unhandled | *none* | 8 bytes | *(header only)* |
| 77 | `GOTO` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 78 | `GOSUB` | implemented | `0x506B30` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 79 | `S_PLUS_I` | shared | `0x506D60` | 8 bytes | *(header only)* |
| 80 | `I_PLUS_S` | shared | `0x507110` | 8 bytes | *(header only)* |
| 81 | `S_PLUS_S` | shared | `0x506ED0` | 8 bytes | *(header only)* |
| 82 | `S_MINUS_I` | shared | `0x506D60` | 8 bytes | *(header only)* |
| 83 | `I_MINUS_S` | shared | `0x507110` | 8 bytes | *(header only)* |
| 84 | `S_MINUS_S` | shared | `0x506ED0` | 8 bytes | *(header only)* |
| 85 | `SET` | unhandled | *none* | 8 bytes | *(header only)* |
| 86 | `S_LESS_I` | shared | `0x506D60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 87 | `S_LESS_S` | shared | `0x506ED0` | 8 bytes | *(header only)* |
| 88 | `S_LEQUAL_I` | shared | `0x506D60` | 8 bytes | *(header only)* |
| 89 | `S_LEQUAL_S` | shared | `0x506ED0` | 8 bytes | *(header only)* |
| 90 | `S_GREATER_I` | shared | `0x506D60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 91 | `S_GREATER_S` | shared | `0x506ED0` | 8 bytes | *(header only)* |
| 92 | `S_GEQUAL_I` | shared | `0x506D60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 93 | `S_GEQUAL_S` | shared | `0x506ED0` | 8 bytes | *(header only)* |
| 94 | `S_EQUAL_I` | shared | `0x506D60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 95 | `S_EQUAL_S` | shared | `0x506ED0` | 8 bytes | *(header only)* |
| 96 | `INCREMENT` | implemented | `0x507A70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 97 | `DECREMENT` | implemented | `0x507B50` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 98 | `IF_JUMP` | implemented | `0x506AF0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 99 | `FORWARD_DECLARE` | unhandled | *none* | 8 bytes | *(header only)* |
| 100 | `MAKE_CAR_DUMMY` | implemented | `0x508220` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 101 | `MAP_ZONE1` | unhandled | *none* | 8 bytes | *(header only)* |
| 102 | `MAP_ZONE_SET` | implemented | `0x504150` | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 103 | `SET_CAR_DENSITY` | shared | `0x508280` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 104 | `SET_GOOD_CAR` | shared | `0x508280` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 105 | `SET_BAD_CAR` | shared | `0x508280` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 106 | `SET_POLICE_CAR` | shared | `0x508280` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 107 | `SET_PED_DENSITY` | shared | `0x508280` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 108 | `SET_MUGGER` | shared | `0x508280` | 8 bytes | *(header only)* |
| 109 | `SET_CARTHIEF` | shared | `0x508280` | 8 bytes | *(header only)* |
| 110 | `SET_ELVIS` | shared | `0x508280` | 8 bytes | *(header only)* |
| 111 | `SET_GANG` | shared | `0x508280` | 8 bytes | *(header only)* |
| 112 | `SET_POLICE_PED` | shared | `0x508280` | 8 bytes | *(header only)* |
| 113 | `POINT_ARROW_AT` | shared | `0x5086F0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 114 | `POINT_ARROW_3D` | shared | `0x508550` | 24 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20) |
| 115 | `ARROW_COLOUR` | implemented | `0x508DC0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 116 | `REMOVE_ARROW` | implemented | `0x508E80` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 117 | `DISPLAY_MESSAGE` | shared | `0x5093C0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 118 | `DISPLAY_BRIEF` | shared | `0x5093C0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 119 | `DISPLAY_TIMER` | implemented | `0x5096E0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 120 | `CLEAR_TIMERS` | implemented | `0x50B690` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 121 | `IS_CHAR_IN_CAR` | implemented | `0x509C10` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 122 | `IS_CHAR_IN_MODEL` | implemented | `0x509C90` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 123 | `IS_CHAR_IN_ANY_CAR` | implemented | `0x509D00` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 124 | `IS_CHAR_STOPPED` | implemented | `0x509E70` | 8 bytes | *(header only)* |
| 125 | `IS_CHAR_STUNNED` | implemented | `0x50C3B0` | 8 bytes | *(header only)* |
| 126 | `CHECK_HEALTH` | implemented | `0x509030` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 127 | `HAS_CHAR_DIED` | implemented | `0x509BB0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 128 | `STORE_CAR_INFO` | implemented | `0x509180` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 129 | `CHECK_CAR_DAMAGE` | implemented | `0x508F00` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 130 | `CHECK_CAR_DRIVER` | shared | `0x50CB70` | 8 bytes | *(header only)* |
| 131 | `SET_CHAR_OBJ1` | implemented | `0x5097D0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 132 | `SET_CHAR_OBJ2` | implemented | `0x50A200` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 133 | `SET_CHAR_OBJ3` | implemented | `0x50A3E0` | 24 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20) |
| 134 | `IS_CHAR_OBJ_PASS` | implemented | `0x509810` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 135 | `IS_CHAR_OBJ_FAIL` | implemented | `0x509880` | 8 bytes | *(header only)* |
| 136 | `SEND_CHAR_FOOT` | unhandled | *none* | 8 bytes | *(header only)* |
| 137 | `SEND_CHAR_CAR` | unhandled | *none* | 8 bytes | *(header only)* |
| 138 | `GIVE_WEAPON1` | shared | `0x5098E0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 139 | `IS_CAR_IN_BLOCK` | implemented | `0x509990` | 24 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20) |
| 140 | `DELETE_ITEM` | implemented | `0x509D60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 141 | `ADD_SCORE1` | shared | `0x509D90` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 142 | `EXPLODE` | shared | `0x509ED0` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 143 | `EXPLODE_BUILDING` | implemented | `0x509F60` | 8 bytes | *(header only)* |
| 144 | `EXPLODE_ITEM` | shared | `0x50C5A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 145 | `LOCATE_CHAR_ANY` | unhandled | *none* | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 146 | `LOCATE_CHAR_ONFOOT` | unhandled | *none* | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 147 | `LOCATE_CHAR_BY_CAR` | unhandled | *none* | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 148 | `STOP_LOCATE_CHAR_ANY` | unhandled | *none* | 8 bytes | *(header only)* |
| 149 | `STOP_LOCATE_CHAR_FOOT` | unhandled | *none* | 8 bytes | *(header only)* |
| 150 | `STOP_LOCATE_CHAR_CAR` | unhandled | *none* | 8 bytes | *(header only)* |
| 151 | `SET_THREAT_SEARCH` | shared | `0x50BBD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 152 | `SET_THREAT_REACT` | shared | `0x50BBD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 153 | `ADD_GROUP` | shared | `0x50BBD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 154 | `IS_CAR_WRECKED` | shared | `0x50CB70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 155 | `CHANGE_CAR_REMAP` | implemented | `0x50A570` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 156 | `CHANGE_CHAR_REMAP` | implemented | `0x50A5B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 157 | `CHECK_CAR_MODEL` | implemented | `0x50A610` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 158 | `CHECK_CAR_REMAP` | implemented | `0x50A670` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 159 | `CHECK_CAR_BOTH` | implemented | `0x50A6E0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 160 | `IS_ITEM_ONSCREEN` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 161 | `DELAY_HERE` | implemented | `0x50A940` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 162 | `DELAY` | implemented | `0x50A980` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 163 | `CLEAR_WANTED_LEVEL` | implemented | `0x50BA30` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 164 | `ALT_WANTED_LEVEL` | shared | `0x50BA70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 165 | `IS_CHAR_FIRE_ONSCREEN` | implemented | `0x50B3D0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 166 | `DRIVER_OUT_CAR` | implemented | `0x50B5A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 167 | `CHAR_TO_DRIVE_CAR` | shared | `0x50B4F0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 168 | `ANSWER_PHONE` | implemented | `0x50B180` | 8 bytes | *(header only)* |
| 169 | `SEND_CAR_TO_BLOCK` | implemented | `0x50BB80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 170 | `GIVE_DRIVER_BRAKE` | implemented | `0x50B600` | 8 bytes | *(header only)* |
| 171 | `CHAR_TO_BACKDOOR` | shared | `0x50B4F0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 172 | `PLAY_SOUND` | unhandled | *none* | 8 bytes | *(header only)* |
| 173 | `SET_NO_COLLIDE` | implemented | `0x50B8B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 174 | `CLEAR_NO_COLLIDE` | unhandled | *none* | 8 bytes | *(header only)* |
| 175 | `CAR_DRIVE_AWAY` | implemented | `0x50B440` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 176 | `IS_CHAR_FIRING_AREA` | implemented | `0x50B910` | 28 bytes | `var` (2B @8), `pad` (2B @10), `x1` (4B @12), `y1` (4B @16), `x2` (4B @20), `y2` (4B @24) |
| 177 | `OPEN_DOOR` | shared | `0x50C8A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 178 | `CLOSE_DOOR` | shared | `0x50C8A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 179 | `SET_DOOR_AUTO` | shared | `0x50C8A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 180 | `SET_DOOR_MANUAL` | shared | `0x50C8A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 181 | `ROAD_ON_OFF` | implemented | `0x50CB20` | 8 bytes | *(header only)* |
| 182 | `ADD_NEW_BLOCK` | implemented | `0x50CAB0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 183 | `REMOVE_BLOCK` | implemented | `0x50C9F0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 184 | `LOWER_LEVEL` | implemented | `0x50CA30` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 185 | `CHANGE_BLOCK_SIDE` | shared | `0x50CA70` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 186 | `CHANGE_BLOCK_LID` | shared | `0x50CA70` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 187 | `CHANGE_BLOCK_TYPE` | shared | `0x50CA70` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 188 | `GET_CAR_FROM_CRANE` | implemented | `0x50B470` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 189 | `CAR_WRECK_IN_LOCATION` | implemented | `0x50BAD0` | 32 bytes | `var` (2B @8), `pad` (2B @10), `x1` (4B @12), `y1` (4B @16), `x2` (4B @20), `y2` (4B @24), `pad` (4B @28) |
| 190 | `CAR_SUNK` | shared | `0x50CB70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 191 | `CAR_IN_AIR` | shared | `0x50CB70` | 8 bytes | *(header only)* |
| 192 | `CHECK_NUM_LIVES` | unhandled | *none* | 8 bytes | *(header only)* |
| 193 | `GET_NUM_LIVES` | shared | `0x50DD00` | 8 bytes | *(header only)* |
| 194 | `CHECK_SCORE` | implemented | `0x50B6F0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 195 | `GET_SCORE` | implemented | `0x50B760` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 196 | `CHECK_MULT` | unhandled | *none* | 8 bytes | *(header only)* |
| 197 | `GET_MULT` | shared | `0x50DD00` | 8 bytes | *(header only)* |
| 198 | `CHECK_RESPECT_GREATER` | unhandled | *none* | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 199 | `CHECK_RESPECT_LESS` | unhandled | *none* | 8 bytes | *(header only)* |
| 200 | `CAR_DAMAGE_POS` | implemented | `0x50CDB0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 201 | `GET_PASSENGER_NUM` | implemented | `0x50B9C0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 202 | `CHAR_IN_AIR` | implemented | `0x50DE50` | 8 bytes | *(header only)* |
| 203 | `CHAR_SUNK` | implemented | `0x50DEB0` | 8 bytes | *(header only)* |
| 204 | `LAST_WEAPON_HIT` | unhandled | *none* | 8 bytes | *(header only)* |
| 205 | `ADD_PATROL_POINT` | implemented | `0x50B0E0` | 24 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20) |
| 206 | `GET_CAR_SPEED` | unhandled | *none* | 8 bytes | *(header only)* |
| 207 | `GET_CHAR_CAR_SPEED` | unhandled | *none* | 8 bytes | *(header only)* |
| 208 | `CHECK_CAR_SPEED` | implemented | `0x50E360` | 8 bytes | *(header only)* |
| 209 | `GET_MAX_SPEED` | unhandled | *none* | 8 bytes | *(header only)* |
| 210 | `THREAD_DECLARE1` | unhandled | *none* | 8 bytes | *(header only)* |
| 211 | `THREAD_DECLARE2` | implemented | `0x5045D0` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 212 | `THREAD_DECLARE3` | implemented | `0x504660` | 8 bytes | *(header only)* |
| 213 | `THREAD_DECLARE4` | implemented | `0x5047C0` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 214 | `THREAD_DECLARE5` | shared | `0x504710` | 40 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28), `arg7` (4B @32), `arg8` (4B @36) |
| 215 | `ENABLE_THREAD` | implemented | `0x50ABF0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 216 | `DISABLE_THREAD` | implemented | `0x50ABC0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 217 | `LIGHT_DEC` | unhandled | *none* | 8 bytes | *(header only)* |
| 218 | `LIGHT_DECSET1` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 219 | `CREATE_LIGHT1` | shared | `0x50DA50` | 8 bytes | *(header only)* |
| 220 | `CHANGE_INTENSITY` | implemented | `0x50D870` | 8 bytes | *(header only)* |
| 221 | `CHANGE_COLOUR` | implemented | `0x50D900` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 222 | `CHANGE_RADIUS` | implemented | `0x50D9A0` | 8 bytes | *(header only)* |
| 223 | `SET_GANG_INFO1` | implemented | `0x50B670` | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 224 | `SET_GANG_RESPECT` | implemented | `0x50AC20` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 225 | `SET_CHAR_RESPECT` | shared | `0x50ACF0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 226 | `SET_AMBIENT` | implemented | `0x50B150` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 227 | `CHECK_PHONE` | implemented | `0x50B230` | 8 bytes | *(header only)* |
| 228 | `CHECK_PHONETIMER` | implemented | `0x50B2C0` | 8 bytes | *(header only)* |
| 229 | `STOP_PHONE_RING` | implemented | `0x50B360` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 230 | `SET_DOOR_INFO` | implemented | `0x504950` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 231 | `CHECK_RESPECT_IS` | unhandled | *none* | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 232 | `IS_CHAR_IN_GANG` | implemented | `0x50B7D0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 233 | `TIMER_DECLARE` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 234 | `CHECK_NUM_ALIVE` | implemented | `0x50BC60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 235 | `ADD_CHAR_TO_GROUP` | shared | `0x50BD10` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 236 | `REMOVE_CHAR` | shared | `0x50BD10` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 237 | `SET_MIN_ALIVE` | implemented | `0x50BCD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 238 | `SET_CHAR_SHOOT` | shared | `0x50BBD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 239 | `SET_CHAR_BRAVERY` | shared | `0x50BBD0` | 8 bytes | *(header only)* |
| 240 | `DECLARE_MISSION` | shared | `0x504DD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 241 | `HAS_CAR_WEAPON` | implemented | `0x50BE00` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 242 | `IS_CHAR_IN_ZONE` | implemented | `0x50BF40` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 243 | `IS_CHAR_HORN` | implemented | `0x50BE70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 244 | `CHECK_MAX_PASS` | implemented | `0x50BED0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 245 | `SET_PHONE_DEAD` | implemented | `0x50C040` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 246 | `IS_TRAILER_ATT` | implemented | `0x50C0E0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 247 | `IS_CAR_ON_TRAIL` | implemented | `0x50C1B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 248 | `ENABLE_CRANE` | shared | `0x50C230` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 249 | `DISABLE_CRANE` | shared | `0x50C230` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 250 | `CAR_GOT_DRIVER` | implemented | `0x50C2A0` | 8 bytes | *(header only)* |
| 251 | `SPOTTED_PLAYER` | implemented | `0x50C2F0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 252 | `GET_LAST_PUNCHED` | implemented | `0x50C350` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 253 | `KILL_ALL_PASSENG` | implemented | `0x50C410` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 254 | `IS_GROUP_IN_CAR` | implemented | `0x50C470` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 255 | `PUNCHED_SOMEONE` | implemented | `0x50C4E0` | 8 bytes | *(header only)* |
| 256 | `REMOVE_WEAPON` | implemented | `0x50C990` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 257 | `DO_NOWT` | unhandled | *none* | 8 bytes | *(header only)* |
| 258 | `ADD_CHAR_TO_GANG` | implemented | `0x50C540` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 259 | `MAKE_LEADER` | shared | `0x50BD10` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 260 | `PARK` | shared | `0x50C6F0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 261 | `PARK_FINISHED` | implemented | `0x50CE10` | 8 bytes | *(header only)* |
| 262 | `CHANGE_RESPECT` | shared | `0x50ACF0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 263 | `PHONE_TEMPLATE` | implemented | `0x50CE90` | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 264 | `BEEN_PUNCHED_BY` | implemented | `0x50C760` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 265 | `UPDATE_DOOR` | implemented | `0x50C7D0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 266 | `GIVE_WEAPON2` | shared | `0x5098E0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `pad` (4B @12) |
| 267 | `IS_CAR_CRUSHED` | shared | `0x50CB70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 268 | `SWITCH_GENERATOR1` | shared | `0x50CCB0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 269 | `SWITCH_GENERATOR2` | shared | `0x50CCB0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 270 | `CAR_IN_AREA` | implemented | `0x509A70` | 32 bytes | `var` (2B @8), `pad` (2B @10), `x1` (4B @12), `y1` (4B @16), `x2` (4B @20), `y2` (4B @24), `pad` (4B @28) |
| 271 | `REMOTE_CONTROL` | implemented | `0x50D200` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 272 | `MISSIONSTART` | unhandled | *none* | 8 bytes | *(header only)* |
| 273 | `MISSIONEND` | shared | `0x506B80` | 8 bytes | *(header only)* |
| 274 | `LAUNCH_MISSION` | implemented | `0x50D2E0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 275 | `COUNTER_SAVE` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 276 | `COUNTER_SET_SAVE` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 277 | `SAVE_GAME` | implemented | `0x50D340` | 8 bytes | *(header only)* |
| 278 | `CHANGE_CAR_LOCK` | implemented | `0x50D680` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 279 | `DISPLAY_BRIEF_NOW` | shared | `0x5093C0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 280 | `PARK_NO_RESPAWN` | shared | `0x50C6F0` | 8 bytes | *(header only)* |
| 281 | `ADD_LIVES` | unhandled | *none* | 8 bytes | *(header only)* |
| 282 | `ADD_MULTIPLIER` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 283 | `SET_DIR_OF_TVVAN` | implemented | `0x50DD90` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 284 | `POINT_ONSCREEN` | implemented | `0x50DE00` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 285 | `SET_STATION` | shared | `0x505030` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 286 | `SET_EMPTY_STATION` | shared | `0x505030` | 8 bytes | *(header only)* |
| 287 | `RADIOSTATION_DEC` | implemented | `0x5051D0` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 288 | `START_BONUS1` | unhandled | *none* | 28 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24) |
| 289 | `START_BONUS2` | unhandled | *none* | 8 bytes | *(header only)* |
| 290 | `START_BONUS3` | unhandled | *none* | 28 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24) |
| 291 | `START_BONUS4` | unhandled | *none* | 8 bytes | *(header only)* |
| 292 | `CHECK_BONUS1` | shared | `0x50E0B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 293 | `CHECK_BONUS2` | shared | `0x50E0B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 294 | `CHECK_BONUS3` | shared | `0x50E0B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 295 | `SET_STATION_4` | shared | `0x505210` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 296 | `SET_STATION_3` | shared | `0x505210` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 297 | `SET_STATION_2` | shared | `0x505210` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 298 | `SET_STATION_1` | shared | `0x505210` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 299 | `SETUP_MODEL_CHECK` | implemented | `0x50E120` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 300 | `MODEL_CHECK` | implemented | `0x50E150` | 8 bytes | *(header only)* |
| 301 | `LIGHT_DECSET2` | shared | `0x50DA50` | 36 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28), `arg7` (4B @32) |
| 302 | `CREATE_LIGHT2` | unhandled | *none* | 36 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28), `arg7` (4B @32) |
| 303 | `SET_CAR_GRAPHIC` | implemented | `0x50E460` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 304 | `DECLARE_POLICE` | implemented | `0x5052C0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 305 | `CARBOMB_ACTIVE` | shared | `0x50CB70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 306 | `CHAR_DRIVE_AGGR` | implemented | `0x50E730` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 307 | `CHAR_DRIVE_SPEED` | shared | `0x50E780` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 308 | `S_IS_S_MINUS_S` | shared | `0x50E4F0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 309 | `S_IS_S_PLUS_S` | shared | `0x50E4F0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 310 | `GIVE_CAR_ALARM` | implemented | `0x50E7F0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 311 | `CAR_BULLETPROOF` | shared | `0x50E820` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 312 | `CAR_ROCKETPROOF` | shared | `0x50E820` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 313 | `CAR_FLAMEPROOF` | shared | `0x50E820` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 314 | `IS_ALARM_RINGING` | unhandled | *none* | 8 bytes | *(header only)* |
| 315 | `SET_CHAR_OBJ_FOLLOW` | implemented | `0x50A460` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 316 | `PUT_CAR_ON_TRAILER` | implemented | `0x50E900` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 317 | `CLEAR_BRIEFS` | implemented | `0x50E9A0` | 8 bytes | *(header only)* |
| 318 | `CHECK_HEADS` | implemented | `0x50E9E0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 319 | `FINISH_LEVEL` | implemented | `0x50EA40` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 320 | `CHECK_WEAPONHIT` | implemented | `0x50EB00` | 8 bytes | *(header only)* |
| 321 | `DISPLAY_BRIEF_SOON` | shared | `0x5093C0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 322 | `SET_GANG_INFO2` | unhandled | *none* | 8 bytes | *(header only)* |
| 323 | `MAP_ZONE2` | unhandled | *none* | 8 bytes | *(header only)* |
| 324 | `IS_CHAR_ON_FIRE` | implemented | `0x50ECE0` | 8 bytes | *(header only)* |
| 325 | `BRIEF_ONSCREEN` | implemented | `0x50ED40` | 8 bytes | *(header only)* |
| 326 | `SOUND` | unhandled | *none* | 28 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24) |
| 327 | `SOUND_DECSET` | implemented | `0x505340` | 28 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24) |
| 328 | `CREATE_SOUND` | implemented | `0x50ED80` | 28 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24) |
| 329 | `DO_EASY_PHONE` | implemented | `0x50EDC0` | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 330 | `CHAR_INTO_CAR` | implemented | `0x50F060` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 331 | `DEL_GROUP_IN_CAR` | unhandled | *none* | 8 bytes | *(header only)* |
| 332 | `S_IS_S_MINUS_I` | shared | `0x50E610` | 8 bytes | *(header only)* |
| 333 | `S_IS_S_PLUS_I` | shared | `0x50E610` | 8 bytes | *(header only)* |
| 334 | `S_IS_S_DIV_I` | shared | `0x50E610` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 335 | `S_IS_S_MULT_I` | shared | `0x50E610` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 336 | `S_IS_S_MOD_I` | shared | `0x50E610` | 8 bytes | *(header only)* |
| 337 | `S_IS_S_DIV_S` | shared | `0x50E4F0` | 8 bytes | *(header only)* |
| 338 | `S_IS_S_MULT_S` | shared | `0x50E4F0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 339 | `S_IS_S_MOD_S` | shared | `0x50E4F0` | 8 bytes | *(header only)* |
| 340 | `SET_COUNTER_INT` | implemented | `0x50BDC0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 341 | `SET_COUNTER_VAR` | unhandled | *none* | 8 bytes | *(header only)* |
| 342 | `ADD_SCORE2` | implemented | `0x509E00` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 343 | `FINISH_SCORE` | implemented | `0x505710` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 344 | `TOTAL_MISSIONS` | shared | `0x505430` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 345 | `TOTAL_SECRETS` | shared | `0x505430` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 346 | `PASSED_FLAG` | shared | `0x505580` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 347 | `1_PASSED_FLAG` | shared | `0x505580` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 348 | `2_PASSED_FLAG` | shared | `0x505580` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 349 | `3_PASSED_FLAG` | shared | `0x505580` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 350 | `SUPPRESS_MODEL` | implemented | `0x50F220` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 351 | `SWITCH_GENERATOR3` | shared | `0x50CD30` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 352 | `SWITCH_GENERATOR4` | shared | `0x50CD30` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 353 | `DECLARE_CARLIST` | implemented | `0x505750` | 28 bytes | `arg1` (2B @8), `arg2` (2B @10), `pad` (16B @12) |
| 354 | `DECIDE_POWERUP` | implemented | `0x50F150` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 355 | `CHAR_ARRESTED` | implemented | `0x50E4A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 356 | `ONSCREEN_ACCURACY` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 357 | `WARP_CHAR` | implemented | `0x50F270` | 24 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20) |
| 358 | `WEAP_HIT_CAR` | shared | `0x50EBD0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 359 | `SET_GROUP_TYPE` | implemented | `0x50F3D0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 360 | `CHAR_DO_NOTHING` | implemented | `0x50F410` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 361 | `EMERG_LIGHTS` | implemented | `0x50F450` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 362 | `CHECK_OBJ_MODEL` | implemented | `0x50F4D0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 363 | `CHAR_INVINCIBLE` | shared | `0x50F5E0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 364 | `PED_GRAPHIC` | implemented | `0x50F550` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 365 | `MAKE_MUGGERS` | implemented | `0x50F770` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 366 | `ANY_WEAPON_HIT_CAR` | shared | `0x50EBD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 367 | `LOC_SECOND_CHAR` | unhandled | *none* | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 368 | `STOP_CAR_DRIVE` | implemented | `0x50F900` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 369 | `IS_BUS_FULL` | implemented | `0x50F940` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 370 | `NO_CHARS_OFF_BUS` | implemented | `0x50F9B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 371 | `KILL_CHAR` | implemented | `0x50FA00` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 372 | `SET_GANGCARRATIO` | shared | `0x508280` | 8 bytes | *(header only)* |
| 373 | `SET_SHADING_LEV` | implemented | `0x50FA40` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 374 | `SET_CAR_JAMMED` | implemented | `0x50FA70` | 8 bytes | *(header only)* |
| 375 | `DOOR_DECLARE_S1` | shared | `0x504970` | 44 bytes | `door` (4B @8), `bx` (1B @12), `by` (1B @13), `bz` (1B @14), `face` (1B @15), `gr_id` (1B @16), `open_type` (1B @17), `close_type` (1B @18), `delay` (1B @19), `x1` (4B @20), `y1` (4B @24), `x2` (4B @28), `y2` (4B @32), `pad` (4B @36), `flip` (1B @40), `reversed` (1B @41), `open_target` (2B @42) |
| 376 | `DOOR_DECLARE_S2` | shared | `0x504B80` | 44 bytes | `door` (4B @8), `bx` (1B @12), `by` (1B @13), `bz` (1B @14), `face` (1B @15), `gr_id` (1B @16), `open_type` (1B @17), `close_type` (1B @18), `delay` (1B @19), `x1` (4B @20), `y1` (4B @24), `x2` (4B @28), `y2` (4B @32), `pad` (4B @36), `flip` (1B @40), `reversed` (1B @41), `open_target` (2B @42) |
| 377 | `DOOR_DECLARE_S3` | unhandled | *none* | 8 bytes | *(header only)* |
| 378 | `DOOR_DECLARE_D1` | shared | `0x504970` | 44 bytes | `door` (4B @8), `bx` (1B @12), `by` (1B @13), `bz` (1B @14), `face` (1B @15), `gr_id` (1B @16), `open_type` (1B @17), `close_type` (1B @18), `delay` (1B @19), `x1` (4B @20), `y1` (4B @24), `x2` (4B @28), `y2` (4B @32), `pad` (4B @36), `flip` (1B @40), `reversed` (1B @41), `open_target` (2B @42) |
| 379 | `DOOR_DECLARE_D2` | shared | `0x504B80` | 44 bytes | `door` (4B @8), `bx` (1B @12), `by` (1B @13), `bz` (1B @14), `face` (1B @15), `gr_id` (1B @16), `open_type` (1B @17), `close_type` (1B @18), `delay` (1B @19), `x1` (4B @20), `y1` (4B @24), `x2` (4B @28), `y2` (4B @32), `pad` (4B @36), `flip` (1B @40), `reversed` (1B @41), `open_target` (2B @42) |
| 380 | `DOOR_DECLARE_D3` | unhandled | *none* | 8 bytes | *(header only)* |
| 381 | `LOC_SEC_CHAR_CAR` | unhandled | *none* | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 382 | `LOC_SEC_CHAR_ANY` | unhandled | *none* | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 383 | `SET_RUN_SPEED` | shared | `0x50E780` | 8 bytes | *(header only)* |
| 384 | `SET_STAY_IN_CAR` | shared | `0x50F5E0` | 8 bytes | *(header only)* |
| 385 | `SET_USE_CAR_WEAPON` | shared | `0x50F5E0` | 8 bytes | *(header only)* |
| 386 | `GANG_1_MISSION_TOTAL` | shared | `0x505430` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 387 | `GANG_2_MISSION_TOTAL` | shared | `0x505430` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 388 | `GANG_3_MISSION_TOTAL` | shared | `0x505430` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 389 | `SECRETS_PASSED` | shared | `0x505580` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 390 | `SECRETS_FAILED` | shared | `0x505580` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 391 | `FINISH_MISSION` | implemented | `0x50FAD0` | 8 bytes | *(header only)* |
| 392 | `ADDSCORE_NO_MULT` | shared | `0x509D90` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 393 | `CHANGE_GANG_RESP` | shared | `0x50ACF0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 394 | `CREATE_GANG_CAR1` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 395 | `CREATE_GANG_CAR2` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 396 | `CREATE_GANG_CAR3` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 397 | `CREATE_GANG_CAR4` | shared | `0x507F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 398 | `EXPLODE_LARGE1` | shared | `0x50C5A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 399 | `EXPLODE_LARGE2` | shared | `0x509ED0` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 400 | `SET_ENTER_STATUS` | shared | `0x50FB60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 401 | `BONUS_DECLARE` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 402 | `STORE_BONUS` | implemented | `0x50FAF0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 403 | `EXPLODE_SMALL1` | shared | `0x50C5A0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 404 | `EXPLODE_SMALL2` | shared | `0x509ED0` | 8 bytes | *(header only)* |
| 405 | `EXPLODE_NO_RING1` | shared | `0x50C5A0` | 8 bytes | *(header only)* |
| 406 | `EXPLODE_NO_RING2` | shared | `0x509ED0` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 407 | `SET_ALL_CONTROLS` | shared | `0x50FB60` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 408 | `SET_FAV_CAR` | implemented | `0x50FC20` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 409 | `GROUP_IN_AREA` | unhandled | *none* | 8 bytes | *(header only)* |
| 410 | `SET_CHAR_OCCUPATION` | implemented | `0x509790` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 411 | `SET_KF_WEAPON` | implemented | `0x50FE00` | 8 bytes | *(header only)* |
| 412 | `CLEAR_KF_WEAPON` | implemented | `0x50FED0` | 8 bytes | *(header only)* |
| 413 | `ONSCREEN_COUNTER_DEC` | unhandled | *none* | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 414 | `ADD_ONSCREEN_COUNTER` | implemented | `0x50FF50` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 415 | `CLEAR_COUNTER` | shared | `0x50FFB0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 416 | `CLEAR_CLOCK_ONLY` | shared | `0x50FFB0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 417 | `EMERG_LIGHTS_ON` | shared | `0x50CB70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 418 | `CHANGE_POLICE` | implemented | `0x510030` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 419 | `DESTROY_GROUP` | implemented | `0x510050` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 420 | `CHECK_CURRENT_WEAPON` | implemented | `0x510090` | 8 bytes | *(header only)* |
| 421 | `ALTER_WANTED_LEVEL` | shared | `0x50BA70` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 422 | `START_BASIC_KF` | implemented | `0x510100` | 20 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16) |
| 423 | `DO_BASIC_KF` | implemented | `0x510280` | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 424 | `SET_BONUS_RATING` | implemented | `0x510530` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 425 | `PARKED_CAR_DECSET_2D` | shared | `0x503F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 426 | `PARKED_CAR_DECSET_3D` | shared | `0x503F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 427 | `PARKED_CAR_DECSET_2D_STR` | shared | `0x503F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 428 | `PARKED_CAR_DECSET_3D_STR` | shared | `0x503F80` | 32 bytes | `car_idx` (2B @8), `pad` (2B @10), `x` (4B @12), `y` (4B @16), `z` (4B @20), `rot` (2B @24), `remap` (2B @26), `car_id` (2B @28), `trailer_id` (2B @30) |
| 429 | `DEC_GANG_1_FLAG` | shared | `0x504DD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 430 | `DEC_GANG_2_FLAG` | shared | `0x504DD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 431 | `DEC_GANG_3_FLAG` | shared | `0x504DD0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 432 | `DEATH_ARR_STATE` | shared | `0x50F5E0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 433 | `ADD_TIME` | implemented | `0x510560` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 434 | `CHAR_AREA_ANY_MEANS` | shared | `0x504710` | 8 bytes | *(header only)* |
| 435 | `DEC_DEATH_BASE_1` | shared | `0x506010` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 436 | `DEC_DEATH_BASE_2` | shared | `0x506010` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 437 | `DEC_DEATH_BASE_3` | shared | `0x506010` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 438 | `DO_SAVE_GAME` | implemented | `0x50D3C0` | 32 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20), `arg5` (4B @24), `arg6` (4B @28) |
| 439 | `DO_CRANE_POWERUP` | implemented | `0x5060D0` | 16 bytes | `arg1` (2B @8), `arg2` (2B @10), `arg3` (2B @12), `arg4` (2B @14) |
| 440 | `LEVEL_END_ARROW1` | shared | `0x5086F0` | 8 bytes | *(header only)* |
| 441 | `LEVEL_END_ARROW2` | shared | `0x508550` | 24 bytes | `arg1` (4B @8), `arg2` (4B @12), `arg3` (4B @16), `arg4` (4B @20) |
| 442 | `SET_MODEL_WANTED` | implemented | `0x5105B0` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 443 | `CHECK_DEATH_ARR` | implemented | `0x510600` | 8 bytes | *(header only)* |
| 444 | `FORCE_CLEANUP` | implemented | `0x510660` | 12 bytes | `arg1` (2B @8), `arg2` (2B @10) |
| 445 | `SAVE_RESPECT` | shared | `0x510780` | 8 bytes | *(header only)* |
| 446 | `RESTORE_RESPECT` | shared | `0x510780` | 8 bytes | *(header only)* |
| 448 | `SET_CHAR_MOM_FAT` | unhandled | *none* | 8 bytes | *(header only)* |
| 449 | `IS_CHAR_MOM_FAT` | unhandled | *none* | 8 bytes | *(header only)* |

## Sample Verification of 10 Random Opcodes

### 327: `SOUND_DECSET`
- **Status**: implemented
- **Handler**: `SCRCMD_SOUND_DECSET_505340` (Address `0x505340`)
- **Struct**: `SCR_SOUND_DECSET`
- **Record Size**: 28 bytes (on-disk)
- **Operands**: arg1 (offset 8, size 4), arg2 (offset 12, size 4), arg3 (offset 16, size 4), arg4 (offset 20, size 4), arg5 (offset 24, size 4)

### 57: `CREATE_DESTRUCTOR_2D`
- **Status**: unhandled
- **Handler**: `None` (Address `0x000000`)
- **Struct**: `SCR_CMD_HEADER`
- **Record Size**: 8 bytes (on-disk)
- **Operands**: None

### 12: `CAR_DECSET_2D_STR`
- **Status**: shared
- **Handler**: `SCRCMD_CAR_DECSET_503BC0` (Address `0x503BC0`)
- **Struct**: `SCR_CAR_DATA_DEC`
- **Record Size**: 32 bytes (on-disk)
- **Operands**: car_idx (offset 8, size 2), pad (offset 10, size 2), x (offset 12, size 4), y (offset 16, size 4), z (offset 20, size 4), rot (offset 24, size 2), remap (offset 26, size 2), car_id (offset 28, size 2), trailer_id (offset 30, size 2)

### 379: `DOOR_DECLARE_D2`
- **Status**: shared
- **Handler**: `SCRCMD_DOOR_DECLARE_D2_S2_504B80` (Address `0x504B80`)
- **Struct**: `SCR_DOOR_DATA_DEC`
- **Record Size**: 44 bytes (on-disk)
- **Operands**: door (offset 8, size 4), bx (offset 12, size 1), by (offset 13, size 1), bz (offset 14, size 1), face (offset 15, size 1), gr_id (offset 16, size 1), open_type (offset 17, size 1), close_type (offset 18, size 1), delay (offset 19, size 1), x1 (offset 20, size 4), y1 (offset 24, size 4), x2 (offset 28, size 4), y2 (offset 32, size 4), pad (offset 36, size 4), flip (offset 40, size 1), reversed (offset 41, size 1), open_target (offset 42, size 2)

### 140: `DELETE_ITEM`
- **Status**: implemented
- **Handler**: `SCRCMD_DELETE_ITEM_509D60` (Address `0x509D60`)
- **Struct**: `SCR_CMD_HEADER`
- **Record Size**: 12 bytes (on-disk)
- **Operands**: arg1 (offset 8, size 2), arg2 (offset 10, size 2)

### 125: `IS_CHAR_STUNNED`
- **Status**: implemented
- **Handler**: `SCRCMD_IS_CHAR_STUNNED_50C3B0` (Address `0x50C3B0`)
- **Struct**: `SCR_CMD_HEADER`
- **Record Size**: 8 bytes (on-disk)
- **Operands**: None

### 114: `POINT_ARROW_3D`
- **Status**: shared
- **Handler**: `SCRCMD_POINT_ARROW_3D_508550` (Address `0x508550`)
- **Struct**: `SCR_CMD_HEADER`
- **Record Size**: 24 bytes (on-disk)
- **Operands**: arg1 (offset 8, size 4), arg2 (offset 12, size 4), arg3 (offset 16, size 4), arg4 (offset 20, size 4)

### 71: `NOT`
- **Status**: implemented
- **Handler**: `SCRCMD_NOT_507750` (Address `0x507750`)
- **Struct**: `SCR_CMD_HEADER`
- **Record Size**: 8 bytes (on-disk)
- **Operands**: None

### 377: `DOOR_DECLARE_S3`
- **Status**: unhandled
- **Handler**: `None` (Address `0x000000`)
- **Struct**: `SCR_CMD_HEADER`
- **Record Size**: 8 bytes (on-disk)
- **Operands**: None

### 52: `CREATE_OBJ_2D_STR`
- **Status**: shared
- **Handler**: `SCRCMD_CREATE_OBJ_507CE0` (Address `0x507CE0`)
- **Struct**: `SCR_OBJ_DATA`
- **Record Size**: 28 bytes (on-disk)
- **Operands**: obj (offset 8, size 4), x (offset 12, size 4), y (offset 16, size 4), z (offset 20, size 4), obj_id (offset 24, size 2), rot (offset 26, size 2)

