#include "types.h"

extern f32 memcpy();                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D1660;

u32 fn_800A6CF4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
    s8 sp84;
    u32 *sp80;
    M2C_UNK *sp7C;
    s32 sp78;
    f64 sp40;
    M2C_UNK sp70;
    M2C_UNK sp6C;
    s32 sp68;
    f64 sp60;
    f64 sp58;
    f64 sp50;
    f64 sp48;
    M2C_UNK sp74;
    f64 sp38;
    f64 sp30;
    f64 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r0;
    s32 temp_r3_2;
    s32 var_r27;
    s8 *var_r3;
    u32 temp_r3;
    u8 temp_r4;
    void *temp_r5;
    void *temp_r29;
    u8 *temp_r3_3;
    void *temp_r28;

    if (((s32)0)) {
        goto block_2;
    }
    sp28 = (f64) farg0;
    sp30 = (f64) farg1;
    sp38 = (f64) farg2;
    sp40 = (f64) farg3;
    sp48 = (f64) farg4;
    sp50 = (f64) farg5;
    sp58 = (f64) farg6;
    sp60 = (f64) farg7;
block_2:
    *((s32 *) &sp8) = arg0;
    sp10 = ((s32)0);
    spC = ((s32)0);
    sp14 = ((s32)0);
    sp18 = ((s32)0);
    sp1C = ((s32)0);
    sp20 = ((s32)0);
    sp24 = ((s32)0);
    sp78 = 0x02000000;
    sp7C = &arg_sp8;
    sp80 = &sp8;
    fn_801F7400(&sp84, ((s32)0), (s32) &sp78);
    var_r3 = &sp84;
    temp_r29 = (u8 *)&lbl_802D1660 + 0x2C0;
    temp_r28 = (u8 *)&lbl_802D1660 + 0x260;
    var_r27 = 0;
    goto loop_7;
block_3:
    if ((s8) temp_r4 == 0xD) {
        goto loop_7;
    }
    if ((s8) temp_r4 >= 0xD) {
        goto block_6;
    }
    if ((s8) temp_r4 == 0xA) {
        goto block_8;
    }
block_6:
    M2C_FIELD(temp_r28, f32 *, 0x20) = (f32) M2C_FIELD(temp_r29, f32 *, 0x18);
    if (M2C_FIELD(temp_r28, f32 *, 0x20)) M2C_FIELD(temp_r28, f32 *, 0x24) = (f32) M2C_FIELD(temp_r29, f32 *, 0x1C);
    var_r3 = (signed char *) (fn_80132BA8(var_r3, &sp74, &sp70, &sp6C, &sp68));
    var_r27 = (s32) ((f32) var_r27 + (((f32) sp68 * M2C_FIELD(temp_r28, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(temp_r29, u8 *, 0x26)));
loop_7:
    temp_r4 = (u8) *var_r3;
    if ((s8) temp_r4) {
        goto block_3;
    }
block_8:
    if (var_r27 == 0) {
        goto block_14;
    }
    temp_r3 = arg0 - var_r27;
    temp_r5 = (u8 *)&lbl_802D1660 + 0x2C0;
    temp_r3_2 = M2C_FIELD(temp_r5, s32 *, 8);
    temp_r0 = M2C_FIELD(temp_r5, s32 *, 4) + ((s32) ((temp_r3 >> 0x1FU) + temp_r3) >> 1);
    if (temp_r0 < 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r5, s32 *, 4) = temp_r0;
block_11:
    if (temp_r3_2 < 0) {
        goto block_13;
    }
    M2C_FIELD(temp_r5, s32 *, 8) = temp_r3_2;
block_13:
    temp_r3_3 = (u8 *)&lbl_802D1660 + 0x2C0;
    M2C_FIELD(temp_r3_3, s32 *, 0xC) = (s32) M2C_FIELD(temp_r5, s32 *, 4);
    var_r3 = (signed char *) (fn_800A6738(memcpy(temp_r3_3 + 0x2C, (u8 *)&lbl_802D1660 + 0x340, 0x30), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
block_14:
    return (u32) var_r3;
}
