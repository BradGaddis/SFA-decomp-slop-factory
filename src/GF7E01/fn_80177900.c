#include "types.h"

extern s32 lbl_80385938;
extern u32 lbl_8038593C;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern s32 lbl_8038594C;
extern s32 lbl_80385950;
extern s32 lbl_80385954;
extern s32 lbl_80385958;
extern s32 lbl_8038595C;
extern s32 lbl_80385960;
extern s32 lbl_80385964;
extern s32 lbl_80385968;
extern s32 lbl_80386A68;
extern s32 lbl_80386A6C;
extern s32 lbl_80386A70;
extern s32 lbl_80386A74;
extern s32 lbl_80386A78;
extern s32 lbl_80386A7C;
extern s32 lbl_80386A80;
extern s32 lbl_80386A84;
extern s32 lbl_80386A88;
extern s32 lbl_80386A8C;
extern s32 lbl_80386A90;
extern s32 lbl_80386A94;
extern s32 lbl_80386A98;
extern const f32 lbl_8038AE10;
extern u32 fn_80169B0C(s32);

u32 fn_80177900(s32 arg0, s32 arg1) {
    s32 sp8;
    u32 var_r3;

    sp8 = arg1;
    switch (arg0) {
    case 1:
        lbl_80385938 = arg1;
        break;
    case 2:
        lbl_80386A68 = arg1;
        break;
    case -0x7FFFFFFF: /* 0x80000001 */
        var_r3 = arg1 != 0;
        sp8 = var_r3;
        lbl_80386A6C = var_r3;
        break;
    case 3:
        var_r3 = arg1 != 0;
        sp8 = var_r3;
        if (lbl_8038593C == 0 && var_r3 != 0) {
            var_r3 = fn_80169B0C(var_r3);
        }
        lbl_8038593C = sp8;
        return var_r3;
    case 0x10001:
        lbl_80386A70 = arg1;
        break;
    case 0x10002:
        lbl_80386A74 = arg1;
        break;
    case -0x7FFFFFFE: /* 0x80000002 */
        var_r3 = arg1 != 0;
        sp8 = var_r3;
        lbl_80385940 = var_r3;
        break;
    case -0x7FFFFFFD: /* 0x80000003 */
        var_r3 = arg1 != 0;
        sp8 = var_r3;
        lbl_80385944 = var_r3;
        break;
    case -0x7FFFFFFC: /* 0x80000004 */
        var_r3 = arg1 != 0;
        sp8 = var_r3;
        lbl_80385948 = var_r3;
        break;
    case -0x7FFFFFF3: /* 0x8000000D */
        var_r3 = arg1 != 0;
        sp8 = var_r3;
        lbl_8038594C = var_r3;
        break;
    case -0x7FFFFFFB: /* 0x80000005 */
        lbl_80386A78 = arg1;
        switch (arg1) {
        case 1:
            lbl_80386A7C = 1;
            break;
        case 2:
            lbl_80386A7C = 2;
            break;
        case 3:
            lbl_80386A7C = 3;
            break;
        case 0:
        default:
            lbl_80386A7C = 0;
            break;
        }
        break;
    case -0x7FFFFFF7: /* 0x80000009 */
        lbl_80386A80 = arg1;
        switch (arg1) {
        case 1:
            lbl_80385950 = 0;
            break;
        case 2:
            lbl_80385950 = 0x80000;
            break;
        case 3:
            lbl_80385950 = 0x100000;
            break;
        case 0:
            lbl_80385950 = -1;
            break;
        }
        break;
    case -0x7FFFFFFA: /* 0x80000006 */
        lbl_80386A84 = arg1;
        lbl_80386A88 = (arg1 << 9) & 0x1FE00;
        break;
    case -0x7FFFFFF6: /* 0x8000000A */
        lbl_80386A8C = arg1;
        lbl_80386A90 = (s32)(lbl_8038AE10 * *(f32 *)(void *)&sp8);
        break;
    case -0x7FFFFFF5: /* 0x8000000B */
        lbl_80385954 = arg1;
        if ((u32)(arg1 + 0x10000) != 0xFFFF) {
            lbl_80385958 = (u8)arg1;
        } else {
            lbl_80385958 = -1;
        }
        break;
    case -0x7FFFFFF9: /* 0x80000007 */
        lbl_8038595C = arg1;
        if ((u32)(arg1 + 0x10000) != 0xFFFF) {
            lbl_80385960 = (arg1 << 8) & 0xFF00;
        } else {
            lbl_80385960 = -1;
        }
        break;
    case -0x7FFFFFF8: /* 0x80000008 */
        lbl_80385964 = arg1;
        if ((u32)(arg1 + 0x10000) != 0xFFFF) {
            lbl_80385968 = (arg1 << 5) & 0x1FE0;
        } else {
            lbl_80385968 = -1;
        }
        break;
    case -0x7FFFFFF4: /* 0x8000000C */
        lbl_80386A94 = arg1;
        break;
    case -0x7FFFFFF2: /* 0x8000000E */
        lbl_80386A98 = arg1;
        break;
    }
    return arg0;
}
