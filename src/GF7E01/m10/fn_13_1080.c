#include "types.h"
extern u8 lbl_13_data_7E[];
extern const f32 lbl_13_rodata_15C[];
extern const f32 lbl_13_rodata_160[];
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_13_1038(void);
extern void fn_8001F4C0(void *, u16);


extern M2C_UNK fn_13_24DC();                /* extern */
extern s32 fn_13_2538();                                /* extern */
extern u8 lbl_13_bss_450[];
__declspec(section ".data") extern const f32 lbl_13_rodata_140;
__declspec(section ".data") extern const f32 lbl_13_rodata_144;
__declspec(section ".data") extern const f32 lbl_13_rodata_148;
__declspec(section ".data") extern f32 lbl_13_rodata_14C;
extern const f32 lbl_13_rodata_150[];
extern const f32 lbl_13_rodata_154;
__declspec(section ".data") extern const f32 lbl_13_rodata_158;
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;

void fn_13_1080(u8 *arg0) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0xC))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp38 (*(s32 *)(sp_frame + 0x28))
#define arg_sp3C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame + 0x38))

    u8 *var_r31;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f31;
    s32 temp_r0;

    var_r31 = *(u8 **) lbl_13_bss_450;
    if (var_r31 != NULL && *(u32 *) var_r31 == *(u32 *) (lbl_13_bss_450 + 4)) {
        var_r31 = *(u8 **) lbl_13_bss_450;
    } else {
        var_r31 = NULL;
    }
    fn_8001FDE0(arg0);
    if (!var_r31) {
        goto block_33;
    }
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(var_r31, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(var_r31, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(var_r31, f32 *, 0x88);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_16;
    }
    if (temp_r0 >= 1) {
        goto block_9;
    }
    if ((temp_r0 >= 0) != 0) {
        goto block_11;
    }
    goto block_26;
block_9:
    if (temp_r0 >= 3) {
        goto block_26;
    }
    goto block_25;
block_11:
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_13_rodata_140;
    if (fn_13_2538(M2C_FIELD(arg0, u16 *, 0x106)) == 0) {
        goto block_26;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + lbl_13_rodata_144);
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_13_rodata_148;
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_13_rodata_148;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    arg_sp38 = 0;
    temp_f31 = lbl_13_rodata_14C + (M2C_FIELD(arg0, f32 *, 0x134) - M2C_FIELD(arg0, f32 *, 0x130));
    switch (arg_sp38) {
    case 0:
        arg_sp3C = -1;
        break;
    }
    fn_800D335C((u32) &arg_sp30, (u32) &arg_sp38, (u32) arg0, 0xB0U, 0U, 0U, 0U, 1U, lbl_13_rodata_150[0]);
    *((s32 *) &arg_sp28) = arg_sp38;
    *((s32 *) &arg_sp2C) = arg_sp3C;
    fn_800D2EF8(&arg_sp28, (s32) (arg0 + 0x40));
    arg_sp20 = arg_sp38;
    arg_sp24 = arg_sp3C;
    fn_800D32DC(&arg_sp20, 0, temp_f31, (f32) (lbl_13_rodata_154 + temp_f31));
    arg_sp18 = arg_sp38;
    arg_sp1C = arg_sp3C;
    fn_800D32DC(&arg_sp18, 1, lbl_13_rodata_148, lbl_13_rodata_154);
    goto block_26;
block_16:
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) (M2C_FIELD(arg0, f32 *, 0x130) + lbl_80385B08);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x12C) != 0) {
        goto block_19;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x130) >= M2C_FIELD(arg0, f32 *, 0x138))) {
        goto block_19;
    }
    fn_13_24DC(arg0, 0);
    M2C_FIELD(arg0, u8 *, 0x12C) = 1U;
block_19:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x12C) == 0) {
        goto block_21;
    }
    fn_8010A61C(0, (s32) arg0);
block_21:
    if (!(M2C_FIELD(arg0, f32 *, 0x130) >= M2C_FIELD(arg0, f32 *, 0x134))) {
        goto block_26;
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + lbl_80385B08);
    var_f31 = M2C_FIELD(arg0, f32 *, 0x13C) * lbl_13_rodata_158;
    if (!(var_f31 > lbl_13_rodata_150[0])) {
        goto block_24;
    }
    var_f31 = lbl_13_rodata_150[0];
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    fn_80027C58((u32) arg0, (u32) (var_r31 + 0x80), 0x6BU, 0U, 5U);
block_24:
    fn_8015E8A8(&arg_sp40, arg0 + 0x120, arg0 + 0x110);
    temp_f3 = arg_sp40 * var_f31;
    temp_f2 = arg_sp44 * var_f31;
    temp_f1 = arg_sp48 * var_f31;
    arg_sp40 = temp_f3;
    arg_sp44 = temp_f2;
    arg_sp48 = temp_f1;
    arg_sp40 = temp_f3 + M2C_FIELD(arg0, f32 *, 0x110);
    arg_sp44 = temp_f2 + M2C_FIELD(arg0, f32 *, 0x114);
    arg_sp48 = temp_f1 + M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x160) = arg_sp40;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_sp44;
    M2C_FIELD(arg0, f32 *, 0x168) = arg_sp48;
    fn_8015E8A8(arg0 + 0x140, arg0 + 0x80, &arg_sp40);
    goto block_26;
block_25:
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_13_rodata_148;
block_26:
    fn_800319F0((u32) (arg0 + 0x90), (u32) (arg0 + 0x94), (u32) (arg0 + 0x140));
    if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) == 0) {
        goto block_30;
    }
    if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_29;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x230U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_13_rodata_150[0]);
    fn_8009145C(0x38U, (u32) (arg0 + 0x80), 0U, 0U, lbl_13_rodata_150[0], lbl_13_rodata_148);
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_29:
    fn_8009145C(0x36U, (u32) (arg0 + 0x80), 0U, 0U, lbl_13_rodata_150[0], lbl_13_rodata_148);
    M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
block_30:
    if (fn_13_2538(M2C_FIELD(arg0, u16 *, 0x104)) == 0) {
        goto block_32;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_32:
    fn_800FE83C(0, 0x13, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88));
block_33:
    return;
}

/* ---- fn_13_1528 (matched) ---- */
u8 *fn_13_1528(u8 *arg0, u8 *arg1) {
    u8 *r = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (r != NULL) {
        fn_8002010C(r, 4, 0x1B);
        *(void **)(r + 0x20) = fn_13_1080;
        *(void **)(r + 0x24) = fn_13_1038;
        fn_8001F4C0(r, (u16) * (s16 *)(lbl_13_data_7E));
        *(u16 *)(r + 0xE4) = 1;
        *(u8 *)(r + 0xAC) = 2;
        *(u32 *)(r + 0xA8) = 0x617;
        *(u16 *)(r + 0xC8) |= 0xC000;
        *(f32 *)(r + 0x80) = *(f32 *)(arg1 + 8);
        *(f32 *)(r + 0x84) = lbl_13_rodata_150[0] + *(f32 *)(arg1 + 0xC);
        *(f32 *)(r + 0x88) = *(f32 *)(arg1 + 0x10);
        *(s16 *)(r + 0x104) = *(s16 *)(arg1 + 2);
        *(s16 *)(r + 0x106) = *(s16 *)(arg1 + 0x14);
        *(f32 *)(r + 0x134) = (f32) * (s16 *)(arg1 + 0x16) / lbl_13_rodata_15C[0];
        *(f32 *)(r + 0x138) = (f32) * (s16 *)(arg1 + 0x18) / lbl_13_rodata_15C[0];
        *(f32 *)(r + 0x138) = lbl_13_rodata_160[0];
        *(f32 *)(r + 0x134) = *(f32 *)(r + 0x134) - lbl_13_rodata_160[0];
    }
    return r;
}
