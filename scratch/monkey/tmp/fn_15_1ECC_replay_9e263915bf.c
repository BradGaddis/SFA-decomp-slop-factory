#include "types.h"

extern void fn_15_22B4();
extern void fn_15_22BC();
extern void fn_15_22E8();
extern void fn_15_232C();
__declspec(section ".data") extern const f32 lbl_15_rodata_100;
__declspec(section ".data") extern f32 lbl_15_rodata_12C;
__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern const f32 lbl_15_rodata_140;
__declspec(section ".data") extern f32 lbl_15_rodata_148;
__declspec(section ".data") extern f32 lbl_15_rodata_14C;
__declspec(section ".data") extern f32 lbl_15_rodata_150;
__declspec(section ".data") extern f32 lbl_15_rodata_154;
__declspec(section ".data") extern f32 lbl_15_rodata_158;
__declspec(section ".data") extern f32 lbl_15_rodata_15C;
__declspec(section ".data") extern f32 lbl_15_rodata_160;
__declspec(section ".data") extern f32 lbl_15_rodata_164;
__declspec(section ".data") extern f32 lbl_15_rodata_168;
__declspec(section ".data") extern f32 lbl_15_rodata_16C;
__declspec(section ".data") extern f32 lbl_15_rodata_170;
__declspec(section ".data") extern f32 lbl_15_rodata_174;
__declspec(section ".data") extern f32 lbl_15_rodata_178;
__declspec(section ".data") extern f32 lbl_15_rodata_F8;
__declspec(section ".data") extern f32 lbl_15_rodata_FC;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80386170;

extern M2C_UNK fn_8003D75C;

void fn_15_1ECC(u8 *arg0, s32 arg1) {

    M2C_UNK sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 temp_r31;
    u32 code;
    s32 id;

    arg0 = (u8 *) fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x140);
    if (arg0 != 0) {
        fn_8002010C(arg0, 4U, 0);
        *(s16 *) (arg0 + 0xE4) = 0;
        switch (arg1) {
        default:
            *(f32 *) (arg0 + 0x124) = lbl_15_rodata_148;
            code = 0x247U;
            id = 0x1842;
            break;
        case 5:
        case 15:
        case 25:
            *(f32 *) (arg0 + 0x124) = lbl_15_rodata_14C;
            code = 0x248U;
            id = 0x1843;
            break;
        case 10:
        case 20:
        case 29:
            *(f32 *) (arg0 + 0x124) = lbl_15_rodata_150;
            code = 0x249U;
            id = 0x1844;
            break;
        }
        *(s16 *) (arg0 + 0xDC) = fn_80067D2C(code, arg0, 0U, (s32)(arg0 + 0x40), 0x1810U);
        *(u16 *) (arg0 + 0xC8) = *(u16 *) (arg0 + 0xC8) | 0x2000;
        *(M2C_UNK **) (arg0 + 0xC4) = (int *) (&fn_15_22B4);
        *(s8 *) (arg0 + 0xCC) = 0xC;
        *(s32 *) (arg0 + 0xA8) = id;
        *(s8 *) (arg0 + 0xAC) = 2;
        temp_f1 = fn_8003C92C((s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_154);
        *(f32 *) (arg0 + 0x100) = lbl_15_rodata_130 * temp_f1;
        *(f32 *) (arg0 + 0x104) = lbl_15_rodata_158;
        *(f32 *) (arg0 + 0x108) = lbl_15_rodata_15C;
        *(f32 *) (arg0 + 0x10C) = lbl_15_rodata_140 * temp_f1;
        *(f32 *) (arg0 + 0x110) = (lbl_15_rodata_148 * (f32) arg1) + lbl_15_rodata_160;
        *(f32 *) (arg0 + 0x114) = (lbl_15_rodata_FC * (f32) arg1) + lbl_15_rodata_164;
        *(f32 *) (arg0 + 0x118) = temp_f1;
        *(f32 *) (arg0 + 0x11C) = fn_8003C92C((s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_168);
        *(f32 *) (arg0 + 0x120) = lbl_15_rodata_16C;
        temp_r31 = fn_8003C8FC((s32) &lbl_15_rodata_16C);
        *(s32 *) (arg0 + 0x134) = (s32) (fn_8003C9A4(0x40, 0x100) * temp_r31);
        *(f32 *) (arg0 + 0x12C) = (lbl_15_rodata_170 * (f32) arg1) + lbl_15_rodata_12C;
        *(f32 *) (arg0 + 0x130) = (lbl_15_rodata_174 * (f32) arg1) + lbl_15_rodata_F8;
        *(s8 *) (arg0 + 0x138) = 0;
        *(f32 *) (arg0 + 0x80) = *(f32 *) (arg0 + 0x100);
        *(f32 *) (arg0 + 0x84) = *(f32 *) (arg0 + 0x104);
        *(f32 *) (arg0 + 0x88) = *(f32 *) (arg0 + 0x108);
        *(s32 *) (arg0 + 0x90) = 0;
        *(s32 *) (arg0 + 0x94) = fn_8003C9A4(0, 0xFFFF);
        *(s32 *) (arg0 + 0x98) = 0;
        *(M2C_UNK **) (arg0 + 0x20) = (int *) (&fn_15_232C);
        *(void **) (arg0 + 0x24) = (void *) fn_8003D75C;
        *(M2C_UNK **) (arg0 + 0x2C) = (int *) (&fn_15_22E8);
        *(M2C_UNK **) (arg0 + 0x28) = (int *) (&fn_15_22BC);
        *(u16 *) (arg0 + 6) = *(u16 *) (arg0 + 6) | 1;
        fn_800D335C((u32) &sp28, (u32) &lbl_80386170, arg0, 0xCAU, 0U, 0U, 0U, 1U, *(f32 *) (arg0 + 0x124));
        sp20 = M2C_FIELD(&lbl_80386170, s32 *, 0);
        sp24 = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800D2EF8(&sp20, arg0 + 0x40);
        sp18 = M2C_FIELD(&lbl_80386170, s32 *, 0);
        sp1C = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800D214C(&sp18, 0);
        sp10 = M2C_FIELD(&lbl_80386170, s32 *, 0);
        sp14 = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800D1680(&sp10, -1, (s32) &lbl_15_rodata_178);
        sp8 = M2C_FIELD(&lbl_80386170, s32 *, 0);
        spC = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800E88D4(&sp8);
    }
}
