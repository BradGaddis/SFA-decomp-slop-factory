#include "types.h"

extern M2C_UNK fn_8001475C();                      /* extern */
extern M2C_UNK fn_80014854();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f64 lbl_80388170;
extern const f32 lbl_80388178;
extern f32 lbl_80388190;
extern f32 lbl_803881A0;
extern const f32 lbl_803881A8;
extern const f32 lbl_803881C8;

u32 fn_8007A0A4(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp20;
    f32 sp14;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f31;
    f64 var_f0;
    s32 var_ctr;
    s32 var_r31;
    s32 var_r6;
    u32 var_r4;
    u8 temp_r5;
    void *temp_r29;
    void *temp_r3;
    u8 *var_r24;
    u8 *var_r25;
    u8 *var_r26;

    u8 *sp10;
    u8 *spC;
    u8 *sp1C;
    u8 *sp18;
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) M2C_FIELD(arg2, s16 *, 0);
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) M2C_FIELD(arg2, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) M2C_FIELD(arg2, s16 *, 4);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_80388178;
    M2C_FIELD(arg0, s16 *, 0x15A) = 0;
    M2C_FIELD(arg0, s16 *, 0x15C) = 0;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0;
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_80388178;
    M2C_FIELD(arg0, s16 *, 0x1E6) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E8) = 0;
    M2C_FIELD(arg0, s16 *, 0x1EA) = 0;
    M2C_FIELD(arg0, s16 *, 0x1EC) = 0;
    M2C_FIELD(arg0, s16 *, 0x1EE) = 0;
    M2C_FIELD(arg0, s16 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) M2C_FIELD(arg2, s16 *, 0);
    M2C_FIELD(arg0, s16 *, 0x1E2) = (s16) M2C_FIELD(arg2, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x1E4) = (s16) M2C_FIELD(arg2, s16 *, 4);
    fn_800139B8(arg0 + 0x274, (s32) arg2, 4, (s32) arg1);
    M2C_FIELD(arg0, s16 *, 0x1F2) = 0;
    M2C_FIELD(arg0, s16 *, 0x1F4) = 0;
    fn_8001475C(arg0 + 0x2A4, arg0 + 0x274);
    fn_80013454();
    M2C_FIELD(arg0, f32 *, 0x80) = sp14;
    M2C_FIELD(arg0, f32 *, 0x84) = (float)(u32) (sp18);
    M2C_FIELD(arg0, f32 *, 0x88) = (float)(u32) (sp1C);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x154);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x156);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x158);
    fn_80014E84(arg0 + 0x40, arg0 + 0x154, 4U, (u32) &sp14);
    M2C_FIELD(arg0, s16 *, 0x16C) = -1;
    M2C_FIELD(arg0, s16 *, 0x170) = 0;
    M2C_FIELD(arg0, s16 *, 0x172) = 0;
    M2C_FIELD(arg0, f32 *, 0x174) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_803881A8;
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x174);
    M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x178);
    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) M2C_FIELD(arg0, f32 *, 0x17C);
    M2C_FIELD(arg0, s8 *, 0x1FC) = 0;
    M2C_FIELD(arg0, s8 *, 0x1FD) = 0;
    fn_8007FE10((void *) arg0);
    M2C_FIELD(arg0, s8 *, 0x1FE) = 1;
    M2C_FIELD(arg0, s8 *, 0x1FF) = 2;
    var_r4 = arg0;
    var_r6 = 0;
    M2C_FIELD(arg0, s8 *, 0x367) = 0;
    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    M2C_FIELD(arg0, s8 *, 0x134) = 0;
    M2C_FIELD(arg0, s8 *, 0x135) = 0;
    M2C_FIELD(arg0, f32 *, 0x254) = (f32) lbl_803881C8;
    M2C_FIELD(arg0, s8 *, 0x216) = 1;
    M2C_FIELD(arg0, s8 *, 0x200) = 0;
    M2C_FIELD(arg0, s8 *, 0x201) = 0;
    M2C_FIELD(arg0, s8 *, 0x215) = 0;
    var_ctr = 0x11;
loop_1:
    temp_r5 = M2C_FIELD(arg0 + (var_r6 + 0x23C), M2C_UNK *, 0);
    if ((s16) M2C_FIELD(var_r4, s16 *, 0x21A) < (s8) temp_r5) {
        goto block_3;
    }
    if ((s8) temp_r5 >= 0) {
        goto block_4;
    }
block_3:
    M2C_FIELD(var_r4, s16 *, 0x21A) = (s16) (s8) temp_r5;
block_4:
    var_r4 += 2;
    var_r6 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    M2C_FIELD(arg0, s8 *, 0x219) = 0;
    M2C_FIELD(arg0, f32 *, 0x25C) = (f32) lbl_80388178;
    M2C_FIELD(arg0, s16 *, 0x24E) = 0;
    M2C_FIELD(arg0, s8 *, 0x217) = 0;
    M2C_FIELD(arg0, s8 *, 0x218) = 0;
    M2C_FIELD(arg0, s16 *, 0x1F6) = 0;
    M2C_FIELD(arg0, s16 *, 0x1F8) = 0;
    fn_80094D18(M2C_FIELD(arg0, s32 *, 0x32C), 0x21, (s32) temp_r5);
    fn_80094D18(arg0 + 0x330, 0x21);
    M2C_FIELD(arg0, s16 *, 0x360) = 0x21;
    M2C_FIELD(arg0, s16 *, 0x362) = 0x21;
    M2C_FIELD(arg0, f32 *, 0x358) = (f32) lbl_803881A8;
    M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_803881A8;
    M2C_FIELD(arg0, s8 *, 0x364) = -1;
    M2C_FIELD(arg0, s8 *, 0x365) = -1;
    M2C_FIELD(arg0, s16 *, 0x398) = (s16) M2C_FIELD(arg2, s16 *, 0);
    M2C_FIELD(arg0, s16 *, 0x39A) = (s16) M2C_FIELD(arg2, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x39C) = (s16) M2C_FIELD(arg2, s16 *, 4);
    M2C_FIELD(arg0, s16 *, 0x39E) = 0;
    M2C_FIELD(arg0, u8 *, 0x3A1) = (u8) M2C_FIELD(arg0, u8 *, 0x3A0);
    fn_8003E69C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 2U, lbl_80388178);
    M2C_FIELD(arg0, u8 *, 0x3A0) = 2U;
    var_r31 = 0;
    M2C_FIELD(arg0, f32 *, 0x250) = (f32) lbl_803881A0;
    M2C_FIELD(arg0, u8 *, 0x3A0) = 2U;
    M2C_FIELD(arg0, u8 *, 0x3A1) = 2U;
    M2C_FIELD(arg0, s8 *, 0x3A2) = 0;
    temp_r29 = M2C_FIELD(arg0, void **, 0x108);
    if (temp_r29 == NULL) {
        goto block_12;
    }
    temp_f31 = lbl_80388178;
    var_r26 = temp_r29;
    var_r25 = temp_r29;
    var_r24 = temp_r29;
loop_7:
    fn_800134B4();
    fn_80014340();
    M2C_FIELD(var_r26, s16 *, 0xC8) = 0;
    M2C_FIELD(var_r26, s16 *, 0xCA) = 0;
    M2C_FIELD(var_r26, s16 *, 0xCC) = 0;
    fn_800135E8((s32) &sp20, (s32) (var_r26 + 0xC8), 0, (s32) &sp8);
    M2C_FIELD(var_r25, f32 *, 0x3C) = sp8;
    M2C_FIELD(var_r25, f32 *, 0x40) = (float)(u32) (spC);
    M2C_FIELD(var_r25, f32 *, 0x44) = (float)(u32) (sp10);
    M2C_FIELD(var_r25, f32 *, 0x80) = sp8;
    M2C_FIELD(var_r25, f32 *, 0x84) = (float)(u32) (spC);
    M2C_FIELD(var_r25, f32 *, 0x88) = (float)(u32) (sp10);
    temp_f1 = ((u32) sp10 * (u32) sp10) + ((sp8 * sp8) + ((u32) spC * (u32) spC));
    if (temp_f31 != temp_f1) {
        goto block_9;
    }
    var_f0 = lbl_80388170;
    goto block_10;
block_9:
    var_f0 = (f64) temp_f1 * __frsqrte(temp_f1);
block_10:
    var_r31 += 1;
    M2C_FIELD(var_r24, f32 *, 0x6C) = (f32) var_f0;
    var_r24 += 4;
    M2C_FIELD(var_r26, s16 *, 0xB0) = 0;
    M2C_FIELD(var_r26, s16 *, 0xB2) = 0;
    M2C_FIELD(var_r26, s16 *, 0xB4) = 0;
    M2C_FIELD(var_r26, s16 *, 0xE0) = 0;
    M2C_FIELD(var_r26, s16 *, 0xE2) = 0;
    M2C_FIELD(var_r26, s16 *, 0xE4) = 0;
    var_r26 += 6;
    M2C_FIELD(var_r25, f32 *, 0x1E8) = temp_f31;
    M2C_FIELD(var_r25, f32 *, 0x1EC) = temp_f31;
    M2C_FIELD(var_r25, f32 *, 0x1F0) = temp_f31;
    var_r25 += 0xC;
    if (var_r31 < 4) {
        goto loop_7;
    }
    M2C_FIELD(temp_r29, f32 *, 0x7C) = (f32) lbl_80388190;
block_12:
    M2C_FIELD(arg0, s32 *, 0x100) = 0;
    fn_800355EC(arg0 + 0x368);
    M2C_FIELD(arg0, s8 *, 0xE7) = 0;
    M2C_FIELD(arg0, s8 *, 0xE8) = 0;
    M2C_FIELD(arg0, s16 *, 0xEA) = 0;
    M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
    fn_80014854(arg0 + 0x2DC);
    M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x320) = (f32) lbl_80388178;
    M2C_FIELD(arg0, s16 *, 0x324) = 0;
    M2C_FIELD(arg0, s16 *, 0x326) = 0;
    M2C_FIELD(arg0, s16 *, 0x328) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D8) = -1;
    fn_80032460(arg0, 0x258U);
    M2C_FIELD(arg0, s16 *, 0xEE) = 0x400;
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s16 *, 0x18) = (s16) M2C_FIELD(arg0, s16 *, 0xDE);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s16 *, 0x1A) = (s16) M2C_FIELD(arg0, s16 *, 0xE0);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s16 *, 0x1C) = 0;
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s16 *, 0x1E) = 0;
    M2C_FIELD(arg0, f32 *, 0x264) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x268) = (f32) lbl_80388178;
    M2C_FIELD(arg0, f32 *, 0x26C) = (f32) lbl_80388178;
    temp_r3 = (u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48);
    M2C_FIELD(temp_r3, s8 *, 0x16) = 0;
    M2C_FIELD(arg0, f32 *, 0x270) = (f32) lbl_80388178;
    M2C_FIELD(arg0, s8 *, 0x13A) = -1;
    M2C_FIELD(arg0, s32 *, 0x394) = 0;
    M2C_FIELD(arg0, s8 *, 0x3A6) = 0;
    M2C_FIELD(arg0, f32 *, 0x3A8) = (f32) lbl_803881A8;
    M2C_FIELD(arg0, s8 *, 0x3A5) = 0;
    return (u32) temp_r3;
}
