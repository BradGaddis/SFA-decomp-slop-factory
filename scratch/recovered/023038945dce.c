#include "types.h"

typedef struct {
    s32 x;
    s32 y;
} Pair8;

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
extern Pair8 lbl_802B2900;
extern Pair8 lbl_80386170;

extern u8 *fn_8003D1D4(s32, u8 *, s32, s32);
extern void fn_8002010C(u8 *, u32, s32);
extern s32 fn_80067D2C(u32, u8 *, u32, s32, u32);
extern f32 fn_8003C92C(f32, f32);
extern s32 fn_8003C8FC();
extern s32 fn_8003C9A4(s32, s32);
extern void fn_800D335C(Pair8 *, Pair8 *, u8 *, u32, u32, u32, u32, u32, f32);
extern void fn_800D2EF8(Pair8 *, void *);
extern void fn_800D214C(Pair8 *, s32);
extern void fn_800D1680(Pair8 *, s32, f32);
extern void fn_800E88D4(Pair8 *);
extern void fn_8003D75C();

void fn_15_1ECC(u8 *arg0, s32 arg1) {

    Pair8 h28;
    Pair8 h20;
    Pair8 h18;
    Pair8 h10;
    Pair8 h8;
    f32 temp_f1;
    s32 temp_r31;
    u32 code;
    s32 id;

    arg0 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x140);
    if (arg0 != 0) {
        fn_8002010C(arg0, 4U, 0);
        *(s16 *) (arg0 + 0xE4) = 0;
        switch (arg1) {
        default:
            *(f32 *) (arg0 + 0x124) = lbl_15_rodata_148;
            id = 0x1842;
            code = 0x247U;
            break;
        case 5:
        case 15:
        case 25:
            *(f32 *) (arg0 + 0x124) = lbl_15_rodata_14C;
            id = 0x1843;
            code = 0x248U;
            break;
        case 10:
        case 20:
        case 29:
            *(f32 *) (arg0 + 0x124) = lbl_15_rodata_150;
            id = 0x1844;
            code = 0x249U;
            break;
        }
        *(s16 *) (arg0 + 0xDC) = fn_80067D2C(code, arg0, 0U, (s32)(arg0 + 0x40), 0x1810U);
        *(u16 *) (arg0 + 0xC8) = *(u16 *) (arg0 + 0xC8) | 0x2000;
        *(M2C_UNK **) (arg0 + 0xC4) = (int *) (&fn_15_22B4);
        *(s8 *) (arg0 + 0xCC) = 0xC;
        *(s32 *) (arg0 + 0xA8) = id;
        *(s8 *) (arg0 + 0xAC) = 2;
        temp_f1 = fn_8003C92C(lbl_15_rodata_154, lbl_15_rodata_100);
        *(f32 *) (arg0 + 0x100) = lbl_15_rodata_130 * temp_f1;
        *(f32 *) (arg0 + 0x104) = lbl_15_rodata_158;
        *(f32 *) (arg0 + 0x108) = lbl_15_rodata_15C;
        *(f32 *) (arg0 + 0x10C) = lbl_15_rodata_140 * temp_f1;
        *(f32 *) (arg0 + 0x110) = (lbl_15_rodata_148 * (f32) arg1) + lbl_15_rodata_160;
        *(f32 *) (arg0 + 0x114) = (lbl_15_rodata_FC * (f32) arg1) + lbl_15_rodata_164;
        *(f32 *) (arg0 + 0x118) = temp_f1;
        *(f32 *) (arg0 + 0x11C) = fn_8003C92C(lbl_15_rodata_168, lbl_15_rodata_100);
        *(f32 *) (arg0 + 0x120) = lbl_15_rodata_16C;
        temp_r31 = fn_8003C8FC();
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
        fn_800D335C(&h28, &lbl_80386170, arg0, 0xCAU, 0U, 0U, 0U, 1U, *(f32 *) (arg0 + 0x124));
        h20 = lbl_80386170;
        fn_800D2EF8(&h20, arg0 + 0x40);
        h18 = lbl_80386170;
        fn_800D214C(&h18, 0);
        h10 = lbl_80386170;
        fn_800D1680(&h10, -1, lbl_15_rodata_178);
        h8 = lbl_80386170;
        fn_800E88D4(&h8);
    }
}
