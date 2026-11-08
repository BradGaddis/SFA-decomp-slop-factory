#include "types.h"

void fn_800D6DF4(void);
void fn_80181810(s32 addr, s32 size);
void fn_80181D70(u32, void *);
void fn_801819CC(void *);
void fn_80188110(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void fn_80182604(u32, u32, u32, u32, u32);
void fn_801862C0(s32, s32, s32, s32, s32, s32, s32);
void fn_801850C4(u32, u32);
void fn_801849A4(u32, u32, u32, u32, u32, u32, u32);
void fn_801861BC(u32, u32, u32, u32, u32);
void fn_80184F1C(u32, u32, u32, u32);
void fn_8018507C(s32, s32, s32);
s32 fn_80181854(void);
void DCFlushRange(u32, u32);
s32 fn_801F9500(void);

__declspec(section ".data") extern M2C_UNK lbl_8025B440;
__declspec(section ".data") extern M2C_UNK lbl_8025B410;
__declspec(section ".data") extern M2C_UNK lbl_802D3D80;
extern s32 lbl_80385678;
extern M2C_UNK *lbl_80386288;
extern s32 lbl_8038628C;
extern u32 lbl_80386290;
extern u8 lbl_80386294;
extern const f32 lbl_803899B0;
extern const f32 lbl_803899D0;
extern const f32 lbl_803899FC;
extern f32 lbl_80389A00;

void fn_800F24CC(u32 arg0, u32 arg1) {
    void *temp_r3_3;
    u32 var_r28;
    s32 var_r27;
    s32 temp_r3_2;
    s32 temp_r3;
    f32 temp_f30;
    f32 temp_f29_2;
    f32 temp_f29;
    f32 temp_f28_2;
    f32 temp_f28;
    f32 temp_f27_2;
    f32 temp_f27;
    f32 temp_f26;
    f32 temp_f25;
    s32 sp8;

    fn_800D6DF4();
    if ((s8) lbl_80386294 == 0) {
        lbl_80386290 = 1U;
        lbl_80386294 = 1;
    }
    if ((u32) lbl_80386290 != 0U) {
        lbl_80386288 = &lbl_802D3D80;
        fn_80181810((s32) &lbl_802D3D80, 0xA0);
        fn_80181D70(0U, &lbl_8025B410);
        fn_801819CC(&lbl_8025B440);
        sp8 = 0x3C;
        fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, sp8);
        fn_80182604(0U, 1U, 1U, 0U, 0U);
        fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
        fn_801850C4(0U, 4U);
        fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U);
        fn_801861BC(7U, 0U, 0U, 7U, 0U);
        fn_80184F1C(1U, 4U, 5U, 0U);
        fn_8018507C(1, 3, 0);
        temp_r3_2 = fn_80181854();
        lbl_8038628C = temp_r3_2;
        DCFlushRange((u32) &lbl_802D3D80, (u32) temp_r3_2);
        lbl_80386290 = 0U;
    }
    var_r28 = arg0;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_803899B0;
    var_r27 = 0;
    temp_f30 = lbl_803899D0;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80385678;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_803899FC;
    M2C_FIELD(arg0, s32 *, 0x1C) = 1;
    M2C_FIELD(arg0, s32 *, 0x24) = 1;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) lbl_80389A00;
    temp_r3_3 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_r3_3, u16 *, 0x44) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 0x44) | 0x4000);
    do {
        temp_f27 = M2C_FIELD(arg0, f32 *, 0x18);
        temp_f29 = -temp_f27;
        temp_f27 = temp_f29 + (((temp_f27 - temp_f29) * (f32) fn_801F9500()) / temp_f30);
        temp_f26 = M2C_FIELD(arg0, f32 *, 0x18);
        temp_f28 = -temp_f26;
        temp_f26 = temp_f28 + (((temp_f26 - temp_f28) * (f32) fn_801F9500()) / temp_f30);
        temp_f25 = M2C_FIELD(arg0, f32 *, 0x18);
        temp_f29 = -temp_f25;
        temp_f25 = temp_f29 + (((temp_f25 - temp_f29) * (f32) fn_801F9500()) / temp_f30);
        var_r27 += 1;
        M2C_FIELD(var_r28, f32 *, 0x34) = temp_f25;
        M2C_FIELD(var_r28, f32 *, 0x38) = temp_f26;
        M2C_FIELD(var_r28, f32 *, 0x3C) = temp_f27;
        var_r28 += 0x10;
    } while (var_r27 < 0x1C);
    M2C_FIELD(arg1, s8 *, 0x4C) = 1;
}
