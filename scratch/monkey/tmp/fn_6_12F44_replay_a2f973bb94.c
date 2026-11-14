#include "types.h"

extern M2C_UNK fn_6_C108();             /* extern */
extern u64 fn_6_C1B8(); /* extern */
extern M2C_UNK fn_6_C3CC(); /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_A00;
__declspec(section ".data") extern f32 lbl_6_rodata_AD0;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BA0;
__declspec(section ".data") extern f32 lbl_6_rodata_BA8;
__declspec(section ".data") extern f32 lbl_6_rodata_BB0;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BB4;
__declspec(section ".data") extern f32 lbl_6_rodata_BB8;
__declspec(section ".data") extern f32 lbl_6_rodata_BBC;
__declspec(section ".data") extern f32 lbl_6_rodata_BC0;
__declspec(section ".data") extern f32 lbl_6_rodata_BC4;
__declspec(section ".data") extern f32 lbl_6_rodata_BC8;
__declspec(section ".data") extern f32 lbl_6_rodata_BCC;
__declspec(section ".data") extern f32 lbl_6_rodata_BD4;
__declspec(section ".data") extern f32 lbl_6_rodata_BD8;
__declspec(section ".data") extern f32 lbl_6_rodata_BE0;
__declspec(section ".data") extern f32 lbl_6_rodata_BE4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BE8;
__declspec(section ".data") extern f32 lbl_6_rodata_BF0;
__declspec(section ".data") extern f32 lbl_6_rodata_BF4;
__declspec(section ".data") extern f32 lbl_6_rodata_BFC;
__declspec(section ".data") extern f32 lbl_6_rodata_C00;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C04;
__declspec(section ".data") extern f32 lbl_6_rodata_C10;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C14;
__declspec(section ".data") extern f32 lbl_6_rodata_C1C;
extern M2C_UNK lbl_802A2D0C;

void fn_6_12F44(void *arg0, s32 arg2, s32 arg3) {
    M2C_UNK sp8;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 var_r27;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    u32 temp_r4_2;
    u8 temp_r0;
    u8 temp_r0_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    f32 __m2c_bw8;
    f32 __m2c_bw9;
    f32 __m2c_bw10;
    f32 __m2c_bw11;
    f32 __m2c_bw12;
    fn_800A8E04((s32) arg0, (s32) &lbl_6_rodata_A00, arg2, arg3);
    fn_800A8E04((s32) &lbl_6_rodata_A00, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_BA0));
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
    if ((s32) temp_r0 >= 0x7A) {
        goto block_22;
    }
    if ((s32) temp_r0 >= 0x78) {
        goto block_3;
    }
    goto block_22;
block_3:
    fn_800A70F4((s32) &lbl_6_rodata_AD0, (s32) &lbl_6_rodata_BA8);
    var_r28 = 0;
    goto loop_5;
block_4:
    fn_800A719C(((var_r28 + 1) * 0x65) + 0x14, 0x39);
    __m2c_bw1 = (fn_8001C924(var_r28 + (s8) M2C_FIELD(arg0, u8 *, 0x159)));
    fn_800A6CF4(0x60U, (*( f32 *)(void *)&__m2c_bw1));
    var_r28 += 1;
loop_5:
    if (var_r28 >= 5) {
        goto block_7;
    }
    if ((s32) (var_r28 + (s8) M2C_FIELD(arg0, u8 *, 0x159)) < fn_8001CC7C()) {
        goto block_4;
    }
block_7:
    var_r28_2 = 0;
    goto loop_9;
block_8:
    fn_800A719C(0x14, ((var_r28_2 + 1) * 0x24) + 0x39);
    __m2c_bw2 = (fn_8001C924(var_r28_2 + (s8) M2C_FIELD(arg0, u8 *, 0x15A)));
    fn_800A6CF4(0x60U, (*( f32 *)(void *)&__m2c_bw2));
    var_r28_2 += 1;
loop_9:
    if (var_r28_2 >= 9) {
        goto block_11;
    }
    if ((s32) (var_r28_2 + (s8) M2C_FIELD(arg0, u8 *, 0x15A)) < fn_8001CC7C()) {
        goto block_8;
    }
block_11:
    fn_800A70F4((s32) &lbl_6_rodata_A00);
    var_r27 = 0;
loop_12:
    if ((s32) (var_r27 + (s8) M2C_FIELD(arg0, u8 *, 0x15A)) >= fn_8001CC7C()) {
        goto block_20;
    }
    var_r28_3 = 0;
    temp_r3 = (var_r27 + 1) * 0x24;
loop_14:
    temp_r4 = var_r28_3 + (s8) M2C_FIELD(arg0, u8 *, 0x159);
    if (temp_r4 >= fn_8001CC7C()) {
        goto block_19;
    }
    temp_r3_2 = var_r27 + (s8) M2C_FIELD(arg0, u8 *, 0x15A);
    if (temp_r4 != temp_r3_2) {
        goto block_17;
    }
    fn_800A1160(0x10020093U, ((var_r28_3 + 1) * 0x65) + 0x14, temp_r3 + 0x34, 0x10020000U, lbl_6_rodata_BB0);
    goto block_18;
block_17:
    __m2c_bw3 = (fn_8001CAB4(temp_r3_2));
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, (*( f32 *)(void *)&__m2c_bw3));
    fn_800A719C((s32) (((f32) (((var_r28_3 + 2) * 0x65) + 0x14) - (f32) fn_800A6FE8(&sp8)) - lbl_6_rodata_BB8), temp_r3 + 0x39);
    fn_800A6738();
block_18:
    var_r28_3 += 1;
    if (var_r28_3 < 5) {
        goto loop_14;
    }
block_19:
    var_r27 += 1;
    if (var_r27 < 9) {
        goto loop_12;
    }
block_20:
    if (fn_8001CC7C() == 0) {
        goto block_22;
    }
    fn_800A1160(0x10020093U, 0x14U, 0x34U, lbl_6_rodata_A00);
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x159);
    fn_800A1160(0x10003A17U, ((((s8) M2C_FIELD(arg0, u8 *, 0x157) - (s8) temp_r0_2) + 1) * 0x65) + 0x10, ((((s8) M2C_FIELD(arg0, u8 *, 0x158) - (s8) M2C_FIELD(arg0, u8 *, 0x15A)) + 1) * 0x24) + 0x33, (u32) (s8) temp_r0_2, M2C_FIELD(arg0, f32 *, 0xB4));
block_22:
    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) == 0x79) {
        goto block_24;
    }
    return;
block_24:
    __m2c_bw4 = ((s32) lbl_6_rodata_BBC);
    temp_r4_2 = (u32) (u64) fn_800A1160(0x1002008EU, (u32) (s32) lbl_6_rodata_BBC, (u32) (s32) lbl_6_rodata_BC0, lbl_6_rodata_A00, (*( f32 *)(void *)&__m2c_bw4));
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 2) {
        goto block_29;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) >= 2) {
        goto block_30;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) >= 1) {
        goto block_28;
    }
    return;
block_28:
    fn_800A8DF0((s32) &lbl_6_rodata_A00, (s32) temp_r4_2);
    temp_r27 = (s32) lbl_6_rodata_BC8;
    fn_800A719C((s32) lbl_6_rodata_BC4, temp_r27);
    __m2c_bw5 = (fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x158)));
    fn_800A6CF4(0x94U, (*( f32 *)(void *)&__m2c_bw5));
    fn_800A719C((s32) lbl_6_rodata_BCC, temp_r27);
    fn_800A6738();
    fn_800A719C((s32) lbl_6_rodata_BD4, temp_r27);
    __m2c_bw6 = (fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x157)));
    fn_800A6CF4(0x94U, (*( f32 *)(void *)&__m2c_bw6));
    fn_800A719C((s32) lbl_6_rodata_BD8, temp_r27);
    fn_800A6738();
    temp_r29 = (s32) lbl_6_rodata_BE4;
    fn_6_C108((s32) lbl_6_rodata_BE0, temp_r29, &lbl_6_rodata_BE8);
    __m2c_bw7 = (fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x158)));
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, (*( f32 *)(void *)&__m2c_bw7));
    fn_800A719C((s32) (lbl_6_rodata_BF0 - (f32) fn_800A6FE8(&sp8)), temp_r29);
    fn_800A6738();
    temp_r30 = (s32) lbl_6_rodata_BF4;
    fn_800A719C(temp_r30, temp_r29);
    fn_800A6738();
    temp_r29_2 = (s32) lbl_6_rodata_C00;
    fn_6_C108((s32) lbl_6_rodata_BFC, temp_r29_2, &lbl_6_rodata_C04);
    __m2c_bw8 = (fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x157)));
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, (*( f32 *)(void *)&__m2c_bw8));
    fn_800A719C((s32) (lbl_6_rodata_BF0 - (f32) fn_800A6FE8(&sp8)), temp_r29_2);
    fn_800A6738();
    fn_800A719C(temp_r30, temp_r29_2);
    fn_800A6738();
    return;
block_29:
    fn_800A70F4((s32) &lbl_6_rodata_A00, (s32) temp_r4_2);
    fn_800A8DF0((s32) &lbl_6_rodata_A00);
    temp_r27_2 = (s32) lbl_6_rodata_BC8;
    fn_800A719C((s32) lbl_6_rodata_BC4, temp_r27_2);
    __m2c_bw9 = (fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x158)));
    fn_800A6CF4(0x94U, (*( f32 *)(void *)&__m2c_bw9));
    fn_800A719C((s32) lbl_6_rodata_BCC, temp_r27_2);
    fn_800A6738();
    fn_800A719C((s32) lbl_6_rodata_BD4, temp_r27_2);
    __m2c_bw10 = (fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x157)));
    fn_800A6CF4(0x94U, (*( f32 *)(void *)&__m2c_bw10));
    temp_r27_3 = (s32) lbl_6_rodata_BE4;
    fn_6_C3CC((s32) lbl_6_rodata_C10, temp_r27_3, 0, 0xC, 0, &lbl_6_rodata_C14);
    __m2c_bw11 = (fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x158)));
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, (*( f32 *)(void *)&__m2c_bw11));
    fn_800A719C((s32) (lbl_6_rodata_C1C - (f32) fn_800A6FE8(&sp8)), temp_r27_3);
    fn_800A6738();
    __m2c_bw12 = (fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x157)));
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, (*( f32 *)(void *)&__m2c_bw12));
    fn_800A719C((s32) (lbl_6_rodata_C1C - (f32) fn_800A6FE8(&sp8)), (s32) lbl_6_rodata_C00);
    fn_800A6738();
block_30:
    return;
}
