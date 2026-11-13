#include "types.h"

extern M2C_UNK fn_7_82C4();            /* extern */
extern M2C_UNK fn_7_8310();                          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_7_data_0;
__declspec(section ".data") extern f32 lbl_7_rodata_180;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_70;
__declspec(section ".data") extern f32 lbl_7_rodata_7C;
__declspec(section ".data") extern f32 lbl_7_rodata_84;
__declspec(section ".data") extern f32 lbl_7_rodata_94;
__declspec(section ".data") extern f32 lbl_7_rodata_98;
extern M2C_UNK lbl_8022BE10;
extern M2C_UNK lbl_8022BE28;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E54;

void fn_7_3458(u8 *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f64 temp_f1;
    f64 temp_f1_2;
    s16 var_r0;
    s32 temp_r24;
    s32 temp_r24_4;
    s32 temp_r25;
    s32 temp_r30_2;
    s32 temp_r31;
    s32 temp_r4;
    s8 temp_r29;
    u16 *temp_r4_4;
    u32 temp_r5;
    u32 temp_r5_2;
    u8 *temp_r4_5;
    u32 temp_r5_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    void *temp_r24_2;
    void *temp_r24_3;
    void *temp_r25_2;
    void *temp_r30;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4_2;
    void *temp_r4_3;
    u32 temp_r5_3;

    temp_r31 = arg1 * 0x3C;
    temp_r25 = temp_r31 + 0x110;
    temp_r25_2 = arg0 + temp_r25;
    temp_r30 = arg0 + temp_r25;
    temp_r24 = (s8) M2C_FIELD(temp_r25_2, u8 *, 0x11) * 5;
    temp_r29 = (s8) M2C_FIELD(temp_r30, u8 *, 0x11);
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0x2FC), temp_r24);
    fn_800B0340(((s32)0), M2C_FIELD(arg0, u32 *, 0x208), M2C_FIELD(arg0, u32 *, 0x204), M2C_FIELD(arg0, u32 *, 0x200));
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0x2FC), (s8) M2C_FIELD(temp_r25_2, u8 *, 0x12) + temp_r24);
    fn_7_82C4(arg0, ((s32)0), M2C_FIELD(temp_r25_2, s32 *, 8));
    fn_7_8310(arg0);
    fn_801775E4();
    fn_801800C4((u32) ((u8 *)&lbl_7_data_0 + 0x40), (u32) ((u8 *)&lbl_7_data_0 + 0x50), (u32) ((u8 *)&lbl_7_data_0 + 0x60));
    fn_80180218(0x2000U, farg2 / farg3, lbl_7_rodata_94, lbl_7_rodata_98, ((s32)0), ((s32)0));
    temp_ret = fn_8017703C(farg0, farg1, farg2, farg3, lbl_7_rodata_84, lbl_7_rodata_7C);
    fn_8015D8DC(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0));
    if (temp_r29 != 0) {
        goto block_2;
    }
    if ((u8) M2C_FIELD((&lbl_802A2E54 + arg1), u8 *, 0x10) == 0) {
        goto block_6;
    }
block_2:
    if (temp_r29 != 2) {
        goto block_4;
    }
    if ((u8) M2C_FIELD((&lbl_802A2E54 + arg1), u8 *, 0x10) != 0) {
        goto block_6;
    }
block_4:
    if (temp_r29 != 5) {
        goto block_20;
    }
    if ((u8) M2C_FIELD((&lbl_802A2E54 + arg1), u8 *, 0x10) == 0) {
        goto block_20;
    }
block_6:
    fn_8015CD34();
    if (temp_r29 == 5) {
        goto block_14;
    }
    if (temp_r29 >= 5) {
        goto block_18;
    }
    if (temp_r29 == 2) {
        goto block_10;
    }
    goto block_18;
block_10:
    temp_r24_2 = arg0 + arg1;
    if ((s8) M2C_FIELD(temp_r24_2, u8 *, 0x214) == 0) {
        goto block_12;
    }
    fn_8015D974(((s32)0), ((s32)0));
    goto block_19;
block_12:
    fn_8015D974(((s32)0), ((s32)0));
    if ((s32) M2C_FIELD(temp_r30, s32 *, 8) < 0x62) {
        goto block_19;
    }
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x204);
    temp_r3 = (void *) (M2C_FIELD(arg0, s32 *, 0x64) + ((arg1 << 6) + 0x40));
    M2C_FIELD(temp_r3, f64 *, 0) = (f64) M2C_FIELD(temp_r5, f64 *, 0x600);
    M2C_FIELD(temp_r3, f64 *, 8) = (f64) M2C_FIELD(temp_r5, f64 *, 0x608);
    M2C_FIELD(temp_r3, f64 *, 0x10) = (f64) M2C_FIELD(temp_r5, f64 *, 0x610);
    M2C_FIELD(temp_r3, f64 *, 0x18) = (f64) M2C_FIELD(temp_r5, f64 *, 0x618);
    M2C_FIELD(temp_r3, f64 *, 0x20) = (f64) M2C_FIELD(temp_r5, f64 *, 0x620);
    M2C_FIELD(temp_r3, f64 *, 0x28) = (f64) M2C_FIELD(temp_r5, f64 *, 0x628);
    M2C_FIELD(temp_r3, f64 *, 0x30) = (f64) M2C_FIELD(temp_r5, f64 *, 0x630);
    M2C_FIELD(temp_r3, f64 *, 0x38) = (f64) M2C_FIELD(temp_r5, f64 *, 0x638);
    M2C_FIELD(temp_r24_2, u8 *, 0x214) = 1U;
    goto block_19;
block_14:
    temp_r24_3 = arg0 + arg1;
    if ((s8) M2C_FIELD(temp_r24_3, u8 *, 0x214) == 0) {
        goto block_16;
    }
    fn_8015D974(((s32)0), ((s32)0));
    goto block_19;
block_16:
    fn_8015D974(((s32)0), ((s32)0));
    if ((s32) M2C_FIELD(temp_r30, s32 *, 8) < 0x4F) {
        goto block_19;
    }
    temp_r5_2 = M2C_FIELD(arg0, u32 *, 0x204);
    temp_r3_2 = (void *) (M2C_FIELD(arg0, s32 *, 0x64) + ((arg1 << 6) + 0x140));
    M2C_FIELD(temp_r3_2, f64 *, 0) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x600);
    M2C_FIELD(temp_r3_2, f64 *, 8) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x608);
    M2C_FIELD(temp_r3_2, f64 *, 0x10) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x610);
    M2C_FIELD(temp_r3_2, f64 *, 0x18) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x618);
    M2C_FIELD(temp_r3_2, f64 *, 0x20) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x620);
    M2C_FIELD(temp_r3_2, f64 *, 0x28) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x628);
    M2C_FIELD(temp_r3_2, f64 *, 0x30) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x630);
    M2C_FIELD(temp_r3_2, f64 *, 0x38) = (f64) M2C_FIELD(temp_r5_2, f64 *, 0x638);
    M2C_FIELD(temp_r24_3, u8 *, 0x214) = 1U;
    goto block_19;
block_18:
    fn_8015D974(((s32)0), ((s32)0));
block_19:
    fn_80162108();
    fn_8015CD98();
    goto block_36;
block_20:
    if (temp_r29 != 5) {
        goto block_36;
    }
    if ((u8) M2C_FIELD((&lbl_802A2E54 + arg1), u8 *, 0x10) != 0) {
        goto block_36;
    }
    sp8 = M2C_FIELD(&lbl_7_rodata_70, f32 *, 0);
    spC = M2C_FIELD(&lbl_7_rodata_70, f32 *, 4);
    sp10 = M2C_FIELD(&lbl_7_rodata_70, f32 *, 8);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x318) != 0U) {
        goto block_35;
    }
    if (M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x84) != lbl_7_rodata_84) {
        goto block_35;
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0xBC);
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 3) {
        goto block_32;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 3) {
        goto block_28;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 2) {
        goto block_31;
    }
    goto block_30;
block_28:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 5) {
        goto block_30;
    }
    goto block_33;
block_30:
    var_r0 = 0;
    goto block_34;
block_31:
    var_r0 = (temp_r4 * 0x7E) - 0x3F;
    goto block_34;
block_32:
    var_r0 = (temp_r4 * 0x3F) - 0x3F;
    goto block_34;
block_33:
    var_r0 = (temp_r4 * 0x2A) - 0x3F;
block_34:
    fn_8018A7C0(0xDU, 6U, (u32) var_r0, 0U, (u32) (arg0 + 0x324), lbl_7_rodata_7C);
block_35:
    fn_8015CD34();
    temp_r5_3 = M2C_FIELD(arg0, u32 *, 0x204);
    temp_r30_2 = arg1 << 6;
    temp_r4_2 = (void *) (M2C_FIELD(arg0, s32 *, 0x64) + (temp_r30_2 + 0x40));
    M2C_FIELD(temp_r4_2, f64 *, 0) = (f64) M2C_FIELD(temp_r5_3, f64 *, 0x600);
    M2C_FIELD(temp_r4_2, f64 *, 8) = (f64) M2C_FIELD(temp_r5_3, f64 *, 0x608);
    M2C_FIELD(temp_r4_2, f64 *, 0x10) = (f64) M2C_FIELD(temp_r5_3, f64 *, 0x610);
    M2C_FIELD(temp_r4_2, f64 *, 0x18) = (f64) M2C_FIELD(temp_r5_3, f64 *, 0x618);
    M2C_FIELD(temp_r4_2, f64 *, 0x20) = (f64) M2C_FIELD(temp_r5_3, f64 *, 0x620);
    M2C_FIELD(temp_r4_2, f64 *, 0x28) = (f64) M2C_FIELD(temp_r5_3, f64 *, 0x628);
    temp_f1 = M2C_FIELD(temp_r5_3, f64 *, 0x630);
    M2C_FIELD(temp_r4_2, f64 *, 0x30) = temp_f1;
    M2C_FIELD(temp_r4_2, f64 *, 0x38) = (f64) M2C_FIELD(temp_r5_3, f64 *, 0x638);
    fn_8015D974((f32) temp_f1, ((s32)0));
    fn_80162108();
    fn_8015CD98();
    fn_8015CD34();
    /* add `extern f32 fn_8015D974(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8015D974(((s32)0), ((s32)0));
    fn_8015D840(temp_ret_2, (s32) (u32) (u64) temp_ret_2, ((s32)0));
    fn_8015D484(0x4000U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(M2C_FIELD(arg0, s32 *, 0x64) + (temp_r30_2 + 0x40));
    fn_8015CD98();
    fn_8015CD34();
    temp_r5_4 = M2C_FIELD(arg0, u32 *, 0x204);
    temp_r4_3 = (void *) (M2C_FIELD(arg0, s32 *, 0x64) + (temp_r30_2 + 0x140));
    M2C_FIELD(temp_r4_3, f64 *, 0) = (f64) M2C_FIELD(temp_r5_4, f64 *, 0x3C0);
    M2C_FIELD(temp_r4_3, f64 *, 8) = (f64) M2C_FIELD(temp_r5_4, f64 *, 0x3C8);
    M2C_FIELD(temp_r4_3, f64 *, 0x10) = (f64) M2C_FIELD(temp_r5_4, f64 *, 0x3D0);
    M2C_FIELD(temp_r4_3, f64 *, 0x18) = (f64) M2C_FIELD(temp_r5_4, f64 *, 0x3D8);
    M2C_FIELD(temp_r4_3, f64 *, 0x20) = (f64) M2C_FIELD(temp_r5_4, f64 *, 0x3E0);
    M2C_FIELD(temp_r4_3, f64 *, 0x28) = (f64) M2C_FIELD(temp_r5_4, f64 *, 0x3E8);
    temp_f1_2 = M2C_FIELD(temp_r5_4, f64 *, 0x3F0);
    M2C_FIELD(temp_r4_3, f64 *, 0x30) = temp_f1_2;
    M2C_FIELD(temp_r4_3, f64 *, 0x38) = (f64) M2C_FIELD(temp_r5_4, f64 *, 0x3F8);
    fn_8015D974((f32) temp_f1_2, ((s32)0));
    fn_80162108();
    fn_8015CD98();
    fn_8015CD34();
    temp_ret_3 = fn_8015D974(((s32)0), ((s32)0));
    fn_8015D840(temp_ret_3, (s32) (u32) (u64) temp_ret_3, ((s32)0));
    fn_8015D484(0x4000U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(M2C_FIELD(arg0, s32 *, 0x64) + (temp_r30_2 + 0x140));
    fn_8015CD98();
block_36:
    fn_800AFD24((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 2) >> 1, (s32) M2C_FIELD(arg0, u32 *, 0x208), (s32) M2C_FIELD(arg0, u32 *, 0x204));
    temp_r4_4 = (unsigned short *) (&lbl_8022BE28 + 0x48 + (temp_r29 * 0x10));
    fn_8017B510(*temp_r4_4 + 0x10000000, *(temp_r4_4 + (arg1 * 2)) + 0x10000000);
    fn_8015CD34();
    fn_8015D974(((s32)0), ((s32)0));
    temp_r4_5 = (unsigned char *) (&lbl_8022BE28 + 0x18);
    temp_r24_4 = temp_r29 * 4;
    fn_801621B0((s32) *(temp_r4_5 + temp_r24_4), (s32) temp_r4_5);
    fn_8015CD98();
    fn_80166794((s32) *(&lbl_8022BE10 + temp_r24_4));
    fn_80162418((s32) *(&lbl_8022BE10 + temp_r24_4), (s32) M2C_FIELD(arg0, u32 *, 0x204), (s32) &lbl_7_rodata_180);
    fn_80177604();
    if ((s32) M2C_FIELD((u8 *) arg0, u8 *, temp_r31 + 0x121) != 5) {
        goto block_39;
    }
    if ((u8) M2C_FIELD((&lbl_802A2E54 + arg1), u8 *, 0x10) != 0) {
        goto block_39;
    }
    fn_801775E4();
    fn_8015D1C4();
    fn_8003CB48(M2C_FIELD(arg0, u32 *, 0x54), M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 3);
    fn_8003CA20(M2C_FIELD(arg0, u32 *, 0x54));
    fn_80177604();
block_39:
    return;
}
