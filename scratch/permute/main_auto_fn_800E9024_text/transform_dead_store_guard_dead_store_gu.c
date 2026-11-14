#include "types.h"

extern f32 lbl_80385B08;
extern const s32 lbl_803896FC;
extern f32 lbl_80389708;
extern const f32 lbl_80389710;
extern f32 lbl_80389718;
extern const f32 lbl_80389730;
extern f32 lbl_8038973C;
extern const f32 lbl_8038974C;
extern const f32 lbl_80389750;
extern const f32 lbl_80389754;
extern f32 lbl_80389758;

u32 fn_800E9024(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp1C;
    f32 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f5;
    f32 var_f1;
    u32 temp_r30;
    u8 temp_r0;
    u8 temp_r6;
    void *temp_r3;
    void *var_r4;
    void *var_r5;

    u8 *unkspF;
    u8 *sp20;
    sp10 = 0;
    sp14 = 0;
    sp12 = (s16) ((lbl_8038974C * (lbl_80389750 * lbl_80385B08)) / lbl_80389754);
    fn_800139B8((s32) &sp30, (s32) &sp10, 4, 0);
    temp_r6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 9);
    if (temp_r6 != 0) {
        var_r5 = (void *) (arg0 + temp_r6 + 0x6C);
    } else {
        var_r5 = NULL;
    }
    sp24 = M2C_FIELD(var_r5, f32 *, 0x24);
    sp28 = M2C_FIELD(var_r5, f32 *, 0x28);
    sp2C = M2C_FIELD(var_r5, f32 *, 0x2C);
    if (temp_r6 != 0) {

    }
    fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 9);
    if (temp_r0 != 0) {
        var_r4 = (void *) (arg0 + temp_r0 + 0x6C);
    } else {
        var_r4 = NULL;
    }
    M2C_FIELD(var_r4, f32 *, 0x24) = sp24;
    M2C_FIELD(var_r4, f32 *, 0x28) = sp28;
    if (M2C_FIELD(var_r4, f32 *, 0x28)) M2C_FIELD(var_r4, f32 *, 0x2C) = sp2C;
    fn_80089D18((u32) &sp18, arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 0xA) + 0x6C, sp28, ((s32)0), ((s32)0), ((s32)0));
    sp1C = lbl_80389708;
    temp_f5 = lbl_80389758 * lbl_80385B08;
    temp_r3 = (void *) (arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 0xA));
    M2C_FIELD(temp_r3, f32 *, 0x6C) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x6C) + (sp18 * temp_f5));
    M2C_FIELD(temp_r3, f32 *, 0x70) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x70) + (lbl_80389708 * temp_f5));
    temp_f1 = M2C_FIELD((u32) temp_r3, f32 *, 0x74) + ((u32) sp20 * temp_f5);
    M2C_FIELD(temp_r3, f32 *, 0x74) = temp_f1;
    M2C_FIELD((arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 0xA)), f32 *, 0x70) = (f32) lbl_80389710;
    temp_r30 = arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 0xA) + 0x6C;
    M2C_FIELD(temp_r30, f32 *, 4) = M2C_BITWISE(f32, fn_80066520(temp_r30, 0U, 0U, 0x7FFU, temp_f1));
    var_f1 = lbl_80389708;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x50);
    spC = lbl_803896FC;
    if (var_f1 > temp_f0) {

    } else {
        var_f1 = lbl_8038973C;
        if (temp_f0 > var_f1) {

        } else {
            var_f1 = temp_f0;
        }
    }
    unkspF = (unsigned char *) ((s8) (lbl_80389718 * (var_f1 * lbl_80389730)));
    sp8 = spC;
    fn_800D4BA4(arg0, M2C_BITWISE(f32, fn_800D5908(arg0, (u32) &sp8, -1U)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return M2C_FIELD(arg0, u32 *, 0);
}
