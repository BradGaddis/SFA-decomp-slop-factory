#include "types.h"

extern void fn_15_22B4();
extern void fn_15_22BC();
extern void fn_15_22E8();
extern void fn_15_232C();
__declspec(section ".data") extern const f32 lbl_15_rodata_100;
__declspec(section ".data") extern f32 lbl_15_rodata_12C;
__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern const f32 lbl_15_rodata_140;
__declspec(section ".data") extern const f32 lbl_15_rodata_148;
__declspec(section ".data") extern f32 lbl_15_rodata_14C;
__declspec(section ".data") extern f32 lbl_15_rodata_150;
__declspec(section ".data") extern f32 lbl_15_rodata_154;
__declspec(section ".data") extern const f32 lbl_15_rodata_158;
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
void fn_15_1ECC(s32 arg0, s32 arg1) {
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
    u32 temp_r3;
    u32 temp_ret;
    s32 phi_r31;
    u32 phi_r3;
    u32 b0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x140);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
        switch (arg1) {
        default:
            M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_15_rodata_148;
            phi_r3 = 0x247U;
            phi_r31 = 0x1842;
            break;
        case 5:
        case 15:
        case 25:
            M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_15_rodata_14C;
            phi_r3 = 0x248U;
            phi_r31 = 0x1843;
            break;
        case 10:
        case 20:
        case 29:
            M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_15_rodata_150;
            phi_r3 = 0x249U;
            phi_r31 = 0x1844;
            break;
        }
        M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C(phi_r3, temp_r3, 0U, temp_r3 + 0x40, 0x1810U);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_15_22B4);
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 0xC;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = phi_r31;
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        /* add `extern f32 fn_8003C92C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1 = fn_8003C92C((s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_154);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) (lbl_15_rodata_130 * temp_f1);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) lbl_15_rodata_158;
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) lbl_15_rodata_15C;
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) (lbl_15_rodata_140 * temp_f1);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) ((lbl_15_rodata_148 * (f32) arg1) + lbl_15_rodata_160);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) ((lbl_15_rodata_FC * (f32) arg1) + lbl_15_rodata_164);
        M2C_FIELD(temp_r3, f32 *, 0x118) = temp_f1;
        M2C_FIELD(temp_r3, f32 *, 0x11C) = fn_8003C92C((s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_168);
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) lbl_15_rodata_16C;
        temp_r31 = fn_8003C8FC((s32) &lbl_15_rodata_16C);
        M2C_FIELD(temp_r3, s32 *, 0x134) = (s32) (fn_8003C9A4(0x40, 0x100) * temp_r31);
        M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) ((lbl_15_rodata_170 * (f32) arg1) + lbl_15_rodata_12C);
        M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) ((lbl_15_rodata_174 * (f32) arg1) + lbl_15_rodata_F8);
        M2C_FIELD(temp_r3, s8 *, 0x138) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x104);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x108);
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = fn_8003C9A4(0, 0xFFFF);
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_15_232C);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_15_22E8);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_15_22BC);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        fn_800D335C((u32) &sp28, (u32) &lbl_80386170, temp_r3, 0xCAU, 0U, 0U, 0U, 1U, M2C_FIELD(temp_r3, f32 *, 0x124));
        sp20 = M2C_FIELD(&lbl_80386170, s32 *, 0);
        sp24 = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800D2EF8(&sp20, temp_r3 + 0x40);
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
