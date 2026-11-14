#include "types.h"

extern u32 fn_801819CC();                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80248CD8;
__declspec(section ".data") extern u32 lbl_802D1CA0;
__declspec(section ".data") extern M2C_UNK lbl_802D1D00;
__declspec(section ".data") extern M2C_UNK lbl_802FA170;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern s32 lbl_80386038;
extern f32 lbl_80386908;
extern const f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern void lbl_803869E0[];
extern f32 lbl_80388E50;

u32 fn_800A7708(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
    u16 s0;
    u8 var_r3;
    s32 sp28Arr[5];p28Arr[3];
    s32 sp28Arr[4];
    u32 temp_r30;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28;
    u32 temp_r28_2;
    u32 temp_r29;
    s32 sp14;
    M2C_UNK sp2C;
    u32 b0;

    if ((s32) arg0 == 0x20000000) {
        goto block_10;
    }
    if ((s32) arg0 >= 0x20000000) {
        goto block_6;
    }
    if ((s32) !arg0) {
        goto block_10;
    }
    if ((s32) arg0 >= 0) {
        goto block_14;
    }
    if ((s32) arg0 >= 0x80000001) {
        goto block_14;
    }
    goto block_13;
block_6:
    if ((s32) arg0 == 0x60000000) {
        goto block_12;
    }
    if ((s32) arg0 >= 0x60000000) {
        goto block_14;
    }
    if ((s32) arg0 == 0x40000000) {
        goto block_11;
    }
    goto block_14;
block_10:
    *((s32 *) &temp_r28) = lbl_80386038;
    fn_8018687C(0U, 0U, 0U, 0x40000U, 0U);
    fn_80186694(0, 0x400, 0x400, 8);
    fn_80186430(0U, 0U, 0U, 5U, 1U, 1U, 1U, 0U, lbl_80388E50, lbl_80388E50, lbl_80388E50);
    fn_80186B70(0U, 1U, 0U, 0U, 1U, 0U, 0U);
    fn_80186794(0, temp_r28);
    fn_80186E00((s32) &lbl_802D1D00, 0xC0000, 1);
    fn_80186A80(0, 0xC0000, 2);
    goto block_14;
block_11:
    fn_8017BAAC(0x10002A2AU, (u32) &sp28Arr[0], (u32) &sp28Arr[1]);
    fn_8017B684(0x10002A2A, &sp28Arr[2], &sp28Arr[3], NULL);
    fn_8018687C(0U, 0U, 0U, 0x40000U, 0U);
    fn_80186694(0, (s32) (u16) sp28Arr[2], (s32) (u16) sp28Arr[3], 8);
    fn_80186430(0U, 0U, 0U, 5U, 1U, 1U, 1U, 0U, lbl_80388E50, lbl_80388E50, lbl_80388E50);
    fn_80186B70(0U, 1U, 0U, 0U, 1U, 0U, 0U);
    fn_80186794(0, sp28Arr[0]);
    fn_80186E00(sp28Arr[1], 0xC0000, 1);
    fn_80186A80(0, 0xC0000, 2);
    goto block_14;
block_12:
    fn_8017BAAC(0x100029F9U, (u32) &sp28Arr[0], (u32) &sp28Arr[1]);
    fn_8017B684(0x100029F9, &sp28Arr[2], &sp28Arr[3], NULL);
    fn_8018687C(0U, 0U, 0U, 0x40000U, 0U);
    fn_80186694(0, (s32) (u16) sp28Arr[2], (s32) (u16) sp28Arr[3], 8);
    fn_80186430(0U, 0U, 0U, 5U, 1U, 1U, 1U, 0U, lbl_80388E50, lbl_80388E50, lbl_80388E50);
    fn_80186B70(0U, 1U, 0U, 0U, 1U, 0U, 0U);
    fn_80186794(0, sp28Arr[0]);
    fn_80186E00(sp28Arr[1], 0xC0000, 1);
    fn_80186A80(0, 0xC0000, 2);
    goto block_14;
block_13:
    fn_8017BAAC(0x10002AF9U, (u32) &sp28Arr[0], (u32) &sp28Arr[1]);
    fn_8017B684(0x10002AF9, &sp28Arr[2], &sp28Arr[3], NULL);
    fn_8018687C(0U, 0U, 0U, 0x40000U, 0U);
    fn_80186694(0, (s32) (u16) sp28Arr[2], (s32) (u16) sp28Arr[3], 8);
    fn_80186430(0U, 0U, 0U, 5U, 1U, 1U, 1U, 0U, lbl_80388E50, lbl_80388E50, lbl_80388E50);
    fn_80186B70(0U, 1U, 0U, 0U, 1U, 0U, 0U);
    fn_80186794(0, sp28Arr[0]);
    fn_80186E00(sp28Arr[1], 0xC0000, 1);
    fn_80186A80(0, 0xC0000, 2);
block_14:
    if ((u32) lbl_802D1CA0 == 0U) {
        goto block_19;
    }
    if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) == 0) {
        goto block_17;
    }
    var_r3 = fn_80141898() == 0;
    goto block_18;
block_17:
    var_r3 = 1;
block_18:
    fn_801891D4((u32) var_r3, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908, ((s32)0));
  temp_r29 = fn_801EFB1C(lbl_80386914, ((s32)0));
     temp_r28_2 = fn_801EFB1C(lbl_80386910, ((s32)0));
    temp_r30 = fn_801EFB1C(lbl_80386918, ((s32)0));
    fn_80189314(fn_801EFB1C(lbl_8038691C, ((s32)0)), (s32) temp_r30, (s32) temp_r29, (s32) temp_r28_2);
block_19:
    fn_801884DC((u32) &lbl_802FA170, 1U);
    PSMTXIdentity((s32) &sp2C);
    fn_80187990((u32) &sp2C, 0U, 1U, ((s32)0));
    fn_80187260((u32) &sp2C, 0U);
    sp28Arr[4] = M2C_FIELD(arg1, M2C_UNK *, 0);
    fn_80184810(4, &sp28Arr[4]);
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, ((s32)0));
    fn_80181D70(0U);
    fn_80182604(1U, 1U, 1U, 0U, 0U, ((s32)0));
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 8U, 0xAU, 0xFU, 0U, 0U, 0U);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
    fn_801849A4(4U, 0U, 0U, 0U, 0U, 0U, 2U, ((s32)0));
    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U, ((s32)0));
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_8018507C(0, 0, 0);
    fn_80184FD0(1U, 4U, 5U, 0xFU, (u32) (u8) lbl_80385940, (u32) (u8) lbl_80385944, (u32) (u8) lbl_80385948);
    fn_8018916C(1);
    return fn_801819CC(&lbl_80248CD8);
}
