#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215A48;
__declspec(section ".data") extern M2C_UNK lbl_8025F4F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D7E28;
__declspec(section ".data") extern M2C_UNK lbl_802D7E38;
extern s32 lbl_80385AF4;
extern volatile u32 lbl_80385B14;
extern const f32 lbl_8038A380;
extern const f32 lbl_8038A384;
extern const f32 lbl_8038A388;
extern const f32 lbl_8038A38C;
extern const f32 lbl_8038A390;
extern const f32 lbl_8038A394;
extern const f32 lbl_8038A3A0;
extern const f32 lbl_8038A3A4;
extern volatile f32 lbl_8038A3A8;
extern f32 lbl_8038A3AC;
extern f32 lbl_8038A3B0;
extern const f32 lbl_8038A3BC;
extern const f32 lbl_8038A3C4;
extern f32 lbl_8038A3C8;
extern f32 lbl_8038A3CC;
extern f32 lbl_8038A3D0;
extern const f32 lbl_8038A3DC;
extern const f32 lbl_8038A3E0;
extern const f32 lbl_8038A3E8;
extern f32 lbl_8038A3EC;
extern const f32 lbl_8038A3F0;
extern const f32 lbl_8038A3F4;
extern const f32 lbl_8038A3F8;
extern const f32 lbl_8038A3FC;
extern const f32 lbl_8038A400;
extern f32 lbl_8038A404;
extern const f32 lbl_8038A408;
extern const f32 lbl_8038A40C;

extern f32 fn_8015EFD0();
u32 fn_80111718(u32 arg0, f32 farg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x60))
#define arg_sp10 (*(f32 *)(sp_frame - 0x50))
#define arg_sp14 (*(f32 *)(sp_frame - 0x4C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x48))
#define arg_sp1C (*(f32 *)(sp_frame - 0x44))

    f32 temp_f1;
    f32 __attribute__((aligned(16))) temp_f1_2;
    f32 __attribute__((aligned(16))) temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 var_f31;
    f32 var_f31_2;
    s32 temp_r29;
    u32 temp_r28;
    u32 var_r3;

    var_r3 = arg0;
    temp_r28 = var_r3;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) {
        goto block_36;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) != 0) {
        goto block_36;
    }
    if ((u32) lbl_80385B14 >= 4U) {
        goto block_36;
    }
    var_r3 = (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D);
    if (var_r3 != 0) {
        goto block_18;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 0) {
        goto block_18;
    }
    fn_8016F89C(temp_r28 + 0x40);
    var_f31 = lbl_8038A388;
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_8;
    }
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x22C) >= 0xF) {
        goto block_8;
    }
    var_f31 = (lbl_8038A388 + fn_8015EFD0(M2C_FIELD(temp_r28, s32 *, 0x240))) * lbl_8038A384;
block_8:
    fn_800FADE0(lbl_8038A3A4, lbl_8038A3A8, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r28, f32 *, 0xC0) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0xC4) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0xC8) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0xCC) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_10:
    M2C_FIELD(temp_r28, f32 *, 0xCC) = var_f31;
    fn_800FB560(temp_r28 + 0x90, (u32) M2C_FIELD(temp_r28, s32 *, 0x228), 2U, lbl_8038A390, lbl_8038A390, lbl_8038A380);
    fn_800FADE0(lbl_8038A3EC, lbl_8038A3A8, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_12;
    }
    M2C_FIELD(temp_r28, f32 *, 0xC0) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0xC4) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0xC8) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0xCC) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_12:
    M2C_FIELD(temp_r28, f32 *, 0xCC) = var_f31;
    fn_800FB560(temp_r28 + 0x90, (u32) M2C_FIELD(temp_r28, s32 *, 0x22C), 2U, lbl_8038A390, lbl_8038A390, lbl_8038A380);
    fn_800FADE0(lbl_8038A3F0, lbl_8038A3A8, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    M2C_FIELD(temp_r28, f32 *, 0xB4) = (f32) lbl_8038A3F4;
    M2C_FIELD(temp_r28, f32 *, 0xB0) = (f32) lbl_8038A3F4;
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_14;
    }
    M2C_FIELD(temp_r28, f32 *, 0xC0) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0xC4) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0xC8) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0xCC) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_14:
    M2C_FIELD(temp_r28, f32 *, 0xCC) = var_f31;
    fn_800FB560(temp_r28 + 0x90, M2C_FIELD(temp_r28, u32 *, 0x230), 2U, lbl_8038A390, lbl_8038A390, lbl_8038A380);
    fn_800FADE0(lbl_8038A3B0, lbl_8038A3A8, lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_16;
    }
    M2C_FIELD(temp_r28, f32 *, 0x110) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0x114) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0x118) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0x11C) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_16:
    M2C_FIELD(temp_r28, f32 *, 0x11C) = var_f31;
    fn_8016F89C(temp_r28 + 0xE0);
    M2C_FIELD(temp_r28, s32 *, 0x224) = (s32) (M2C_FIELD(temp_r28, s32 *, 0x224) + 1);
    M2C_FIELD(temp_r28, s32 *, 0x158) = (s32) (M2C_FIELD(temp_r28, s32 *, 0x224) * (0x10000 / (s32) (lbl_80385AF4 * 0xB4)));
    fn_8016F89C(temp_r28 + 0x130);
    M2C_FIELD(temp_r28, s32 *, 0x1A8) = (s32) (M2C_FIELD(temp_r28, s32 *, 0x224) * (0x10000 / (s32) (lbl_80385AF4 * 0x3C)));
    var_r3 = fn_8016F89C(temp_r28 + 0x180);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_36;
    }
    temp_f1 = M2C_FIELD(temp_r28, f32 *, 0x234);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = temp_f1;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = temp_f1;
    M2C_FIELD(temp_r28, f32 *, 0x20C) = fn_8015EFD0((s32) (lbl_8038A3F8 * (M2C_FIELD(temp_r28, f32 *, 0x234) / lbl_8038A3FC)));
    fn_8016F89C(temp_r28 + 0x1D0);
    temp_f1_2 = M2C_FIELD(temp_r28, f32 *, 0x238);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = temp_f1_2;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = temp_f1_2;
    M2C_FIELD(temp_r28, f32 *, 0x20C) = fn_8015EFD0((s32) (lbl_8038A3F8 * (M2C_FIELD(temp_r28, f32 *, 0x238) / lbl_8038A3FC)));
    fn_8016F89C(temp_r28 + 0x1D0);
    temp_f1_3 = M2C_FIELD(temp_r28, f32 *, 0x23C);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = temp_f1_3;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = temp_f1_3;
    M2C_FIELD(temp_r28, f32 *, 0x20C) = fn_8015EFD0((s32) (lbl_8038A3F8 * (M2C_FIELD(temp_r28, f32 *, 0x23C) / lbl_8038A3FC)));
    return fn_8016F89C(temp_r28 + 0x1D0);
block_18:
    if (var_r3 != 1) {
        goto block_36;
    }
    temp_r29 = lbl_80385B14 * 4;
    fn_800FADE0(lbl_8038A3C4 + *((u8 *)&lbl_802D7E28 + temp_r29), lbl_8038A3C8 + *((u8 *)&lbl_802D7E38 + temp_r29), lbl_8038A394, lbl_8038A3CC, lbl_8038A3D0);
    fn_8016F89C(temp_r28 + 0x40);
    var_f31_2 = lbl_8038A388;
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x22C) >= 0xF) {
        goto block_22;
    }
    var_f31_2 = (lbl_8038A388 + fn_8015EFD0(M2C_FIELD(temp_r28, s32 *, 0x240))) * lbl_8038A384;
block_22:
    fn_800FADE0(lbl_8038A400 + (lbl_8038A390 + *((u8 *)&lbl_802D7E28 + temp_r29)), lbl_8038A400 + *((u8 *)&lbl_802D7E38 + temp_r29), lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_24;
    }
    M2C_FIELD(temp_r28, f32 *, 0xC0) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0xC4) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0xC8) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0xCC) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_24:
    M2C_FIELD(temp_r28, f32 *, 0xB4) = (f32) lbl_8038A3A0;
    M2C_FIELD(temp_r28, f32 *, 0xB0) = (f32) lbl_8038A3A0;
    M2C_FIELD(temp_r28, f32 *, 0xCC) = var_f31_2;
    fn_800FB560(temp_r28 + 0x90, (u32) M2C_FIELD(temp_r28, s32 *, 0x228), 2U, lbl_8038A390, lbl_8038A390, lbl_8038A380);
    fn_800FADE0(lbl_8038A404 + *((u8 *)&lbl_802D7E28 + temp_r29), lbl_8038A400 + *((u8 *)&lbl_802D7E38 + temp_r29), lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_26;
    }
    M2C_FIELD(temp_r28, f32 *, 0xC0) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0xC4) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0xC8) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0xCC) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_26:
    M2C_FIELD(temp_r28, f32 *, 0xCC) = var_f31_2;
    M2C_FIELD(temp_r28, f32 *, 0xB4) = (f32) lbl_8038A3A0;
    M2C_FIELD(temp_r28, f32 *, 0xB0) = (f32) lbl_8038A3A0;
    fn_800FB560(temp_r28 + 0x90, (u32) M2C_FIELD(temp_r28, s32 *, 0x22C), 2U, lbl_8038A390, lbl_8038A390, lbl_8038A380);
    fn_800FADE0(lbl_8038A38C + *((u8 *)&lbl_802D7E28 + temp_r29), lbl_8038A400 + *((u8 *)&lbl_802D7E38 + temp_r29), lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    M2C_FIELD(temp_r28, f32 *, 0xB4) = (f32) lbl_8038A408;
    M2C_FIELD(temp_r28, f32 *, 0xB0) = (f32) lbl_8038A408;
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_28;
    }
    M2C_FIELD(temp_r28, f32 *, 0xC0) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0xC4) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0xC8) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0xCC) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_28:
    M2C_FIELD(temp_r28, f32 *, 0xCC) = var_f31_2;
    fn_800FB560(temp_r28 + 0x90, M2C_FIELD(temp_r28, u32 *, 0x230), 2U, lbl_8038A390, lbl_8038A390, lbl_8038A380);
    fn_800FADE0(lbl_8038A3E8 + *((u8 *)&lbl_802D7E28 + temp_r29), lbl_8038A400 + *((u8 *)&lbl_802D7E38 + temp_r29), lbl_8038A394, lbl_8038A390, lbl_8038A3AC);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_30;
    }
    M2C_FIELD(temp_r28, f32 *, 0x110) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0x114) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0x118) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0x11C) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
block_30:
    M2C_FIELD(temp_r28, f32 *, 0x11C) = var_f31_2;
    fn_8016F89C(temp_r28 + 0xE0);
    arg_sp10 = M2C_FIELD(&lbl_80215A48, f32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_80215A48, f32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_80215A48, f32 *, 8);
    arg_sp1C = M2C_FIELD(&lbl_80215A48, f32 *, 0xC);
    fn_800FADE0(lbl_8038A3DC + *((u8 *)&lbl_802D7E28 + temp_r29), lbl_8038A3E0 + *((u8 *)&lbl_802D7E38 + temp_r29), lbl_8038A394, lbl_8038A3C8, lbl_8038A3C8);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_32;
    }
    M2C_FIELD(temp_r28, f32 *, 0x160) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0x164) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0x168) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0x16C) = (f32) M2C_FIELD(&lbl_8025F4F0, f32 *, 0xC);
    goto block_33;
block_32:
    M2C_FIELD(temp_r28, f32 *, 0x160) = arg_sp10;
    M2C_FIELD(temp_r28, f32 *, 0x164) = arg_sp14;
    M2C_FIELD(temp_r28, f32 *, 0x168) = arg_sp18;
    M2C_FIELD(temp_r28, f32 *, 0x16C) = arg_sp1C;
block_33:
    /* add `extern f32 fn_8016F89C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8016F89C(temp_r28 + 0x130);
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x228) != 0) {
        goto block_36;
    }
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x22C) >= 0x1E) {
        goto block_36;
    }
    fn_800FADE0(lbl_8038A40C + (lbl_8038A3DC + *((u8 *)&lbl_802D7E28 + temp_r29)), lbl_8038A40C + (lbl_8038A3E0 + *((u8 *)&lbl_802D7E38 + temp_r29)), lbl_8038A394, lbl_8038A3BC, lbl_8038A3BC);
    temp_f1_4 = M2C_FIELD(temp_r28, f32 *, 0x234);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = temp_f1_4;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = temp_f1_4;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1F0) * lbl_8038A3A0);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1F4) * lbl_8038A3A0);
    M2C_FIELD(temp_r28, f32 *, 0x20C) = fn_8015EFD0((s32) (lbl_8038A3F8 * (M2C_FIELD(temp_r28, f32 *, 0x234) / lbl_8038A3FC)));
    M2C_FIELD(temp_r28, f32 *, 0x20C) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x20C) * lbl_8038A3F4);
    fn_8016F89C(temp_r28 + 0x1D0);
    temp_f1_5 = M2C_FIELD(temp_r28, f32 *, 0x238);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = temp_f1_5;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = temp_f1_5;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1F0) * lbl_8038A3A0);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1F4) * lbl_8038A3A0);
    M2C_FIELD(temp_r28, f32 *, 0x20C) = fn_8015EFD0((s32) (lbl_8038A3F8 * (M2C_FIELD(temp_r28, f32 *, 0x238) / lbl_8038A3FC)));
    M2C_FIELD(temp_r28, f32 *, 0x20C) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x20C) * lbl_8038A3F4);
    fn_8016F89C(temp_r28 + 0x1D0);
    temp_f1_6 = M2C_FIELD(temp_r28, f32 *, 0x23C);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = temp_f1_6;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = temp_f1_6;
    M2C_FIELD(temp_r28, f32 *, 0x1F0) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1F0) * lbl_8038A3A0);
    M2C_FIELD(temp_r28, f32 *, 0x1F4) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1F4) * lbl_8038A3A0);
    M2C_FIELD(temp_r28, f32 *, 0x20C) = fn_8015EFD0((s32) (lbl_8038A3F8 * (M2C_FIELD(temp_r28, f32 *, 0x23C) / lbl_8038A3FC)));
    M2C_FIELD(temp_r28, f32 *, 0x20C) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x20C) * lbl_8038A3F4);
    var_r3 = fn_8016F89C(temp_r28 + 0x1D0);
block_36:
    return var_r3;
}
