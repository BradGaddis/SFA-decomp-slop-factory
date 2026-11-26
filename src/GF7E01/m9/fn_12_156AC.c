#include "types.h"
extern u32 jumptable_12_data_848[9];
extern f64 lbl_12_rodata_8E8;
extern f64 lbl_12_rodata_8F0;
extern u32 lbl_12_rodata_8F8[15];
extern u32 lbl_12_rodata_93C;
extern u32 lbl_12_rodata_944;
extern u32 lbl_12_rodata_950;
extern u32 lbl_12_rodata_968;
extern u32 lbl_12_rodata_96C;
extern f32 lbl_12_rodata_970;
extern u32 lbl_12_rodata_974;
extern u32 lbl_12_rodata_978;
extern f64 lbl_802A2B50[2];
extern u32 lbl_802A2B60[107];
extern f64 lbl_802B2900[16];

extern f32 fn_80026E48(); /* float-returning */
extern f32 fn_80028700(); /* float-returning */
extern u32 lbl_12_rodata_97C;
extern u8 lbl_80223CE8[];
extern M2C_UNK fn_12_1B894(); /* extern */
extern M2C_UNK fn_12_E7D4();                 /* extern */

void fn_12_156AC(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[388] __attribute__((aligned(16)));
#define arg_sp0 (*(u8* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spBC (*(u16 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spD0 (*(s32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(s32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(s32 *)(sp_frame + 0xB8))
#define arg_spDC (*(u16 *)(sp_frame + 0xBC))
#define arg_spF0 (*(u32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(s32 *)(sp_frame + 0xD8))
#define arg_spFC (*(s32 *)(sp_frame + 0xDC))
#define arg_sp100 (*(s32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(s32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(s32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(s32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(s32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(s32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(s32 *)(sp_frame + 0xF8))
#define arg_sp11C (*(s32 *)(sp_frame + 0xFC))
#define arg_sp120 (*(s32 *)(sp_frame + 0x100))
#define arg_sp124 (*(s32 *)(sp_frame + 0x104))
#define arg_sp128 (*(s32 *)(sp_frame + 0x108))
#define arg_sp130 (*(f32 *)(sp_frame + 0x110))
#define arg_sp134 (*(f32 *)(sp_frame + 0x114))
#define arg_sp138 (*(f32 *)(sp_frame + 0x118))
#define arg_sp19C (*(s32 *)(sp_frame + 0x17C))
#define arg_sp1A0 (*(f32 *)(sp_frame + 0x180))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r7;
    s16 var_r3;
    s32 temp_r3_6;
    s32 temp_r4;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 var_r25;
    s32 temp_div32;
    s32 var_r27;
    s32 var_r30;
    u16 temp_r3_9;
    u8 *var_r24;
    u32 temp_r0;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u8 *temp_r31;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r4_2;

    fn_801243BC(arg0 + 0xE8);
    fn_80106FBC(&arg_sp130);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0x1D0) = arg_sp130;
    M2C_FIELD(arg0, f32 *, 0x1D4) = arg_sp134;
    M2C_FIELD(arg0, f32 *, 0x1D8) = arg_sp138;
    goto block_137;
block_2:
    fn_8001DA20(0U, (u32) &arg_sp80);
    fn_8015E8A8(arg0 + 0x1F0, &arg_sp80, arg0 + 0x200);
    M2C_FIELD(arg0, f32 *, 0x200) = arg_sp80;
    M2C_FIELD(arg0, f32 *, 0x204) = arg_sp84;
    M2C_FIELD(arg0, f32 *, 0x208) = arg_sp88;
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x2F0);
    temp_r31 = (unsigned char *)(M2C_FIELD(arg0, s32 *, 0x154) + (temp_r4 * 0x14));
    if (temp_r4 == 0x10D) {
        goto block_12;
    }
    if (temp_r4 >= 0x10D) {
        goto block_7;
    }
    if (temp_r4 == 0x10B) {
        goto block_10;
    }
    if (temp_r4 >= 0x10B) {
        goto block_11;
    }
    goto block_15;
block_7:
    if (temp_r4 == 0x10F) {
        goto block_14;
    }
    if (temp_r4 >= 0x10F) {
        goto block_15;
    }
    goto block_13;
block_10:
    var_r30 = 0x105;
    goto block_16;
block_11:
    var_r30 = 0x106;
    goto block_16;
block_12:
    var_r30 = 0x107;
    goto block_16;
block_13:
    var_r30 = 0x108;
    goto block_16;
block_14:
    var_r30 = 0x109;
    goto block_16;
block_15:
    var_r30 = M2C_FIELD(temp_r31, s32 *, 0);
block_16:
    temp_r0 = var_r30 - 0x100;
    switch (temp_r0) {
case 0:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != 0) {
        goto block_21;
    }
    M2C_FIELD(arg0, f32 *, 0x2E4) = (*( f32 *)(u8 *)&(lbl_12_rodata_93C));
    if (M2C_FIELD(temp_r31, s16 *, 8) != 0) {
        goto block_21;
    }
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0xC));
block_21:
    M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
    temp_r7 = M2C_FIELD(temp_r31, s16 *, 6);
    if (temp_r7 == 0) {
        goto block_25;
    }
    temp_r8 = M2C_FIELD(arg0, s32 *, 0x304);
    if (temp_r8 < temp_r7) {
        goto block_24;
    }
    temp_f0 = (f32) ((*( f32 *)(u8 *)&(lbl_12_rodata_944)) / (f32) (M2C_FIELD(temp_r31, s16 *, 4) - temp_r7));
    M2C_FIELD(arg0, f32 *, 0x2E4) = temp_f0 * (f32) (temp_r8 - temp_r7);
    goto block_26;
block_24:
    M2C_FIELD(arg0, f32 *, 0x2E4) = (*( f32 *)(u8 *)&(lbl_12_rodata_93C));
    goto block_26;
block_25:
    temp_f0 = (f32) ((*( f32 *)(u8 *)&(lbl_12_rodata_944)) / (f32) M2C_FIELD(temp_r31, s16 *, 4));
    M2C_FIELD(arg0, f32 *, 0x2E4) = temp_f0 * (f32) M2C_FIELD(arg0, s32 *, 0x304);
block_26:
    temp_r3 = M2C_FIELD(temp_r31, s16 *, 8);
    if (temp_r3 == 0) {
        goto block_29;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) > temp_r3) {
        goto block_29;
    }
    temp_div32 = (s32) temp_r3;
    fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0xC), (*( f32 *)(u8 *)&(lbl_12_rodata_944)) / (f32) temp_div32);
    goto block_32;
block_29:
    temp_r3_2 = M2C_FIELD(temp_r31, s16 *, 0xA);
    if (temp_r3_2 == 0) {
        goto block_32;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != temp_r3_2) {
        goto block_32;
    }
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0x10));
block_32:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) < (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x304) = 0;
    M2C_FIELD(arg0, u8 *, 0x2E0) = (u8) (M2C_FIELD(arg0, u8 *, 0x2E0) + 1);
    M2C_FIELD(arg0, f32 *, 0x2E4) = (*( f32 *)(u8 *)&(lbl_12_rodata_93C));
    M2C_FIELD(arg0, s32 *, 0x2F0) = (s32) (M2C_FIELD(arg0, s32 *, 0x2F0) + 1);
    temp_f1 = (f32) arg_sp19C + arg_sp1A0;
    if ((u32) M2C_FIELD(arg0, s32 *, 0x2F0) < (u32) M2C_FIELD(arg0, u32 *, 0x2F4)) {
        goto block_35;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
    goto block_39;
block_35:
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xDE);
    if (temp_r0_2 > 0x12C) {
        goto block_37;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
    goto block_39;
block_37:
    if (temp_r0_2 > 0x258) {
        goto block_39;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
block_39:
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0) {
        goto block_42;
    }
    if (!(temp_f1 >= (*( f32 *)(u8 *)&(lbl_12_rodata_968)))) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
    goto block_91;
block_42:
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0xF) {
        goto block_91;
    }
    if (!(temp_f1 >= (*( f32 *)(u8 *)&(lbl_12_rodata_96C)))) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
    goto block_91;
case 4:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != 0) {
        goto block_48;
    }
    if (M2C_FIELD(temp_r31, s16 *, 8) != 0) {
        goto block_48;
    }
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0xC));
block_48:
    M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
    temp_r3_3 = M2C_FIELD(temp_r31, s16 *, 0xA);
    if (temp_r3_3 == 0) {
        goto block_51;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != temp_r3_3) {
        goto block_51;
    }
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0x10));
block_51:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) < (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x304) = 0;
    M2C_FIELD(arg0, s32 *, 0x2F0) = (s32) (M2C_FIELD(arg0, s32 *, 0x2F0) + 1);
    temp_f1_2 = (f32) arg_sp19C + arg_sp1A0;
    if ((u32) M2C_FIELD(arg0, s32 *, 0x2F0) < (u32) M2C_FIELD(arg0, u32 *, 0x2F4)) {
        goto block_54;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
    goto block_58;
block_54:
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0xDE);
    if (temp_r0_3 > 0x12C) {
        goto block_56;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
    goto block_58;
block_56:
    if (temp_r0_3 > 0x258) {
        goto block_58;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
block_58:
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0) {
        goto block_61;
    }
    if (!(temp_f1_2 >= (*( f32 *)(u8 *)&(lbl_12_rodata_968)))) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
    goto block_91;
block_61:
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0xF) {
        goto block_91;
    }
    if (!(temp_f1_2 >= (*( f32 *)(u8 *)&(lbl_12_rodata_96C)))) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
    goto block_91;
case 2:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != 0) {
        goto block_68;
    }
    if (M2C_FIELD(temp_r31, s16 *, 8) != 0) {
        goto block_68;
    }
    if (M2C_FIELD(temp_r31, s16 *, 0xA) != 0) {
        goto block_68;
    }
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), M2C_FIELD(temp_r31, s32 *, 0xC));
block_68:
    M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) < (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x304) = 0;
    M2C_FIELD(arg0, s32 *, 0x2F0) = (s32) (M2C_FIELD(arg0, s32 *, 0x2F0) + 1);
    temp_f1_3 = (f32) arg_sp19C + arg_sp1A0;
    if ((u32) M2C_FIELD(arg0, s32 *, 0x2F0) < (u32) M2C_FIELD(arg0, u32 *, 0x2F4)) {
        goto block_71;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
    goto block_75;
block_71:
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0xDE);
    if (temp_r0_4 > 0x12C) {
        goto block_73;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10B;
    goto block_75;
block_73:
    if (temp_r0_4 > 0x258) {
        goto block_75;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
block_75:
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0) {
        goto block_78;
    }
    if (!(temp_f1_3 >= (*( f32 *)(u8 *)&(lbl_12_rodata_968)))) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
    goto block_91;
block_78:
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0xF) {
        goto block_91;
    }
    if (!(temp_f1_3 >= (*( f32 *)(u8 *)&(lbl_12_rodata_96C)))) {
        goto block_91;
    }
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10D;
    goto block_91;
case 5:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != 0) {
        goto block_83;
    }
    M2C_FIELD(arg0, s32 *, 0x308) = (s32) (M2C_FIELD(arg0, s32 *, 0x308) | 1);
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 5);
block_83:
    M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) < 0x30) {
        goto block_91;
    }
    fn_800F9780(arg0 + 0x1B0, arg0 + 0x80, &arg_sp80, arg0 + 0x1F0, (*( f32 *)(u8 *)&(lbl_12_rodata_970)), (*( f32 *)(u8 *)&(lbl_12_rodata_970)));
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 6);
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10C;
    M2C_FIELD(arg0, s32 *, 0x304) = 0;
    goto block_91;
case 7:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != 0) {
        goto block_87;
    }
    M2C_FIELD(arg0, s32 *, 0x308) = (s32) (M2C_FIELD(arg0, s32 *, 0x308) | 1);
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 3);
block_87:
    M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) < 0x54) {
        goto block_91;
    }
    fn_800F9780(arg0 + 0x1B0, arg0 + 0x80, &arg_sp80, arg0 + 0x1F0, (*( f32 *)(u8 *)&(lbl_12_rodata_970)), (*( f32 *)(u8 *)&(lbl_12_rodata_970)));
    fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 4);
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0x10E;
    M2C_FIELD(arg0, s32 *, 0x304) = 0;
    goto block_91;
case 6:
case 8:
    M2C_FIELD(arg0, s32 *, 0x304) = (s32) (M2C_FIELD(arg0, s32 *, 0x304) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) < 0xF0) {
        goto block_91;
    }
    fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    return;
case 1:
case 3:
block_91:
    fn_80124060((s32) arg0, (s32) (arg0 + 0x80), M2C_FIELD(arg0, s32 *, 0x30C), (*( f32 *)(u8 *)&(lbl_80223CE8[0xE18])));
    if (var_r30 == 0x108) {
        goto block_100;
    }
    if (var_r30 >= 0x108) {
        goto block_95;
    }
    if (var_r30 == 0x106) {
        goto block_100;
    }
    goto block_99;
block_95:
    if (var_r30 >= 0x10A) {
        goto block_99;
    }
    fn_800315D8((u32) (arg0 + 0x190), (u32) lbl_802A2B50, 0x44CU, (*( f32 *)(u8 *)&(lbl_12_rodata_944)));
    if ((*( f32 *)(u8 *)&(lbl_12_rodata_93C)) != M2C_FIELD(arg0, f32 *, 0x194)) {
        goto block_98;
    }
    M2C_FIELD(arg0, f32 *, 0x1D0) = arg_sp130;
    M2C_FIELD(arg0, f32 *, 0x1D4) = arg_sp134;
    M2C_FIELD(arg0, f32 *, 0x1D8) = arg_sp138;
    M2C_FIELD(arg0, s32 *, 0x2F0) = 1;
    M2C_FIELD(arg0, u8 *, 0x2E0) = 1U;
block_98:
    arg_sp70 = M2C_FIELD(arg0, f32 *, 0x190);
    arg_sp74 = M2C_FIELD(arg0, f32 *, 0x194);
    arg_sp78 = M2C_FIELD(arg0, f32 *, 0x198);
    fn_800131C4(&arg_sp70, &arg_sp70, arg0 + 0x120);
    M2C_FIELD(arg0, f32 *, 0x190) = arg_sp70;
    M2C_FIELD(arg0, f32 *, 0x194) = arg_sp74;
    M2C_FIELD(arg0, f32 *, 0x198) = arg_sp78;
    fn_8015E874(arg0 + 0x80, arg0 + 0x1A0, arg0 + 0x190);
    goto block_101;
block_99:
    temp_r4_2 = (unsigned char *)(M2C_FIELD(arg0, s32 *, 0x2E8) + (M2C_FIELD(arg0, u8 *, 0x2E0) * 0x44));
    fn_800FA944(&arg_spA0, temp_r4_2, temp_r4_2 + 0xC, temp_r4_2 + 0x18, temp_r4_2 + 0x24, M2C_FIELD(arg0, f32 *, 0x2E4));
    arg_sp70 = arg_spA0;
    arg_sp74 = arg_spA4;
    arg_sp78 = arg_spA8;
    fn_800131C4(&arg_sp70, &arg_sp70, arg0 + 0x120);
    arg_spA0 = arg_sp70;
    arg_spA4 = arg_sp74;
    arg_spA8 = arg_sp78;
    fn_8015E874(arg0 + 0x80, arg0 + 0x1A0, &arg_spA0);
    fn_8015E8A8(arg0 + 0x1E0, &arg_sp130, arg0 + 0x1D0);
    temp_r3_4 = arg0 + 0x80;
    fn_8015E874(temp_r3_4, temp_r3_4, arg0 + 0x1E0);
    goto block_101;
block_100:
    temp_r3_5 = arg0 + 0x80;
    fn_8015E874(temp_r3_5, temp_r3_5, arg0 + 0x1B0);
block_101:
    fn_8001DA20(0U, (u32) &arg_sp80);
    if (var_r30 == 0x107) {
        goto block_107;
    }
    if (var_r30 >= 0x107) {
        goto block_105;
    }
    if (var_r30 >= 0x106) {
        goto block_108;
    }
    goto block_107;
block_105:
    if (var_r30 >= 0x109) {
        goto block_107;
    }
    if (var_r30 < 0x109) {
        goto block_108;
    }
block_107:
    fn_8015E8A8(&arg_sp90, &arg_sp80, arg0 + 0x80);
    fn_8015ECE4();
    fn_8015E904(&arg_sp90, &arg_sp90);
    fn_80123F20((s32) (arg0 + 0x90), (s32) &arg_sp90);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) * -1);
block_108:
    if (var_r30 == 0x103) {
        goto block_134;
    }
    if (var_r30 >= 0x103) {
        goto block_112;
    }
    if (var_r30 >= 0x102) {
        goto block_114;
    }
    goto block_134;
block_112:
    if (var_r30 >= 0x105) {
        goto block_134;
    }
    goto block_128;
block_114:
    temp_r7_2 = M2C_FIELD(arg0, s32 *, 0x304);
    arg_sp28 = M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 0);
    arg_sp2C = M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 4);
    arg_sp20 = M2C_FIELD(&lbl_12_rodata_8F0, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_12_rodata_8F0, s32 *, 4);
    if ((s32) M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 0) != temp_r7_2) {
        goto block_116;
    }
    fn_800F9B10(arg0 + 0x2D0, (u8 *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xD);
    fn_800D335C((u32) &arg_sp18, (u32) (arg0 + 0x29C), (u32) arg0, M2C_FIELD(arg0, u32 *, 0x284), (u32) (arg0 + 0x2D0), 0U, 0U, 1U, (*( f32 *)(u8 *)&(lbl_12_rodata_974)));
    M2C_FIELD(arg0, s8 *, 0x2DC) = 1;
    goto block_118;
block_116:
    if ((s32) M2C_FIELD(&lbl_12_rodata_8E8, s32 *, 4) != temp_r7_2) {
        goto block_118;
    }
    fn_800F9B10(arg0 + 0x2D0, (u8 *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xC);
    fn_800D335C((u32) &arg_sp10, (u32) (arg0 + 0x29C), (u32) arg0, M2C_FIELD(arg0, u32 *, 0x284), (u32) (arg0 + 0x2D0), 0U, 0U, 1U, (*( f32 *)(u8 *)&(lbl_12_rodata_974)));
    M2C_FIELD(arg0, s8 *, 0x2DC) = 2;
block_118:
    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x304);
    if (arg_sp20 != temp_r3_6) {
        goto block_123;
    }
    fn_8009145C(0x42U, (u32) (arg0 + 0x80), 0U, 0U, (*( f32 *)(u8 *)&(lbl_12_rodata_944)), (*( f32 *)(u8 *)&(lbl_12_rodata_93C)));
    fn_800F9B10(&arg_sp60, (u8 *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xD);
    temp_r3_7 = fn_8001DB04(0U);
    if (temp_r3_7 == 0) {
        goto block_121;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = fn_80026E48((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C), (s32) temp_r3_7);
    goto block_122;
block_121:
    M2C_FIELD(arg0, f32 *, 0x11C) = fn_80028700((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C));
block_122:
    fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s32 *, 0x20C), 0U, (u32) &arg_sp60, 1U, (*( f32 *)(u8 *)&(lbl_12_rodata_944)));
    goto block_134;
block_123:
    if (arg_sp24 != temp_r3_6) {
        goto block_134;
    }
    fn_8009145C(0x42U, (u32) (arg0 + 0x80), 0U, 0U, (*( f32 *)(u8 *)&(lbl_12_rodata_944)), (*( f32 *)(u8 *)&(lbl_12_rodata_93C)));
    fn_800F9B10(&arg_sp60, (u8 *) M2C_FIELD(arg0, s32 *, 0x150), arg0 + 0x40, 0xC);
    temp_r3_8 = fn_8001DB04(0U);
    if (temp_r3_8 == 0) {
        goto block_126;
    }
    __m2c_bw2 = (fn_80026E48((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C), (s32) temp_r3_8));
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&__m2c_bw2);
    goto block_127;
block_126:
    M2C_FIELD(arg0, f32 *, 0x11C) = fn_80028700((s32) arg0, (s32) &arg_sp60, (s32) &arg_sp90, M2C_FIELD(arg0, s32 *, 0x20C));
block_127:
    fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s32 *, 0x20C), 0U, (u32) &arg_sp60, 1U, (*( f32 *)(u8 *)&(lbl_12_rodata_944)));
    goto block_134;
block_128:
    arg_spF0 = M2C_FIELD(lbl_12_rodata_8F8, u32 *, 0);
    arg_spF4 = lbl_12_rodata_8F8[1];
    arg_spF8 = lbl_12_rodata_8F8[2];
    arg_spFC = lbl_12_rodata_8F8[3];
    arg_sp100 = lbl_12_rodata_8F8[4];
    arg_sp104 = lbl_12_rodata_8F8[5];
    arg_sp108 = lbl_12_rodata_8F8[6];
    arg_sp10C = lbl_12_rodata_8F8[7];
    arg_sp110 = lbl_12_rodata_8F8[8];
    arg_sp114 = lbl_12_rodata_8F8[9];
    arg_sp118 = lbl_12_rodata_8F8[0xA];
    arg_sp11C = lbl_12_rodata_8F8[0xB];
    arg_sp120 = lbl_12_rodata_8F8[0xC];
    arg_sp124 = lbl_12_rodata_8F8[0xD];
    arg_sp128 = lbl_12_rodata_8F8[0xE];
    if ((s32) M2C_FIELD(arg0, s32 *, 0x304) != (s32) (M2C_FIELD(temp_r31, s16 *, 0xA) + 0x1E)) {
        goto block_134;
    }
    fn_8015D1C4();
    fn_8015D840(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88));
    arg_sp30 = M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp34 = M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp38 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB8C0(&arg_sp30);
    fn_8009145C(0x43U, (u32) (arg0 + 0x80), 0U, 0U, (*( f32 *)(u8 *)&(lbl_12_rodata_944)), (*( f32 *)(u8 *)&(lbl_12_rodata_93C)));
    var_r27 = 5;
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0) {
        goto block_131;
    }
    var_r27 = 3;
block_131:
    var_r24 = (u8 *) &arg_spF0;
    var_r25 = 0;
    goto loop_133;
block_132:
    fn_8015CD34();
    fn_8015EAE8(&arg_sp50, var_r24);
    fn_12_1B894(arg0, arg0 + 0x308, arg0 + 0x80, arg0 + 0x90, &arg_sp50, &arg_sp90, (*( f32 *)(u8 *)&(lbl_12_rodata_978)), (*( f32 *)(u8 *)&(lbl_12_rodata_944)));
    fn_8015CD98();
    var_r24 += 0xC;
    var_r25 += 1;
loop_133:
    if (var_r25 < var_r27) {
        goto block_132;
    }
block_134:
    if (var_r30 != 0x102) {
        goto block_136;
    }
    fn_80094624(M2C_FIELD(arg0, s32 *, 0x150), (*( f32 *)(u8 *)&(lbl_12_rodata_97C)));
    goto block_137;
block_136:
    fn_80094624(M2C_FIELD(arg0, s32 *, 0x150), (*( f32 *)(u8 *)&(lbl_12_rodata_944)));
block_137:
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x260), (u32) (arg0 + 0x278), (u32) (arg0 + 0x250), 0U, 6U, 0U);
    temp_r3_9 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3_9 & 0x4000)) {
        goto block_144;
    }
    if (!(temp_r3_9 & 0x2000)) {
        goto block_143;
    }
    *(u32 *)(sp_frame + 0x20) = M2C_FIELD(arg0, u32 *, 0x80);
    *(u32 *)(sp_frame + 0x24) = M2C_FIELD(arg0, u32 *, 0x84);
    *(u32 *)(sp_frame + 0x28) = M2C_FIELD(arg0, u32 *, 0x88);
    arg_sp44 += (*( f32 *)(u8 *)&(lbl_12_rodata_950));
    fn_80112F24(M2C_FIELD(arg0, u32 *, 0x10), (u32) &arg_sp40, 0x1EU, (u32) (arg0 + 0x1F0));
    fn_8009145C(0x39U, (u32) (arg0 + 0x80), 0U, 0U, (*( f32 *)(u8 *)&(lbl_12_rodata_944)), (*( f32 *)(u8 *)&(lbl_12_rodata_93C)));
    fn_80121C0C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1F0), 0U);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
        goto block_144;
    }
    temp_f0 = (*( f32 *)(u8 *)&(lbl_12_rodata_93C));
    var_r3 = 3;
    arg_spD0 = 0;
    arg_spC0 = temp_f0;
    arg_spC4 = temp_f0;
    arg_spC8 = temp_f0;
    arg_spD4 = 0;
    arg_spD8 = 0;
    arg_spDC = (s16) arg_sp19C;
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) != 0x5E8) {
        goto block_142;
    }
    var_r3 = 1;
block_142:
    arg_spBC = var_r3;
    fn_12_E7D4(M2C_FIELD(arg0, u32 *, 0x10), &arg_spB0);
    goto block_144;
block_143:
    fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    return;
block_144:
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    return;
    }
}
