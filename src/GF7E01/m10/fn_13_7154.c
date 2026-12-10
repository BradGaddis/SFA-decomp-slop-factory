#include "types.h"

extern M2C_UNK fn_13_2560();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern M2C_UNK lbl_13_data_160;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_3FC;
extern f32 lbl_13_rodata_6A0;
extern f32 lbl_13_rodata_6A4;
extern f32 lbl_13_rodata_6BC;
extern f32 lbl_13_rodata_6D0;
extern f32 lbl_13_rodata_728;
extern f32 lbl_13_rodata_72C;
extern f32 lbl_13_rodata_730;
extern f32 lbl_13_rodata_734;
extern f32 lbl_13_rodata_738;
extern f32 lbl_13_rodata_73C;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

extern s32 fn_80020344(s32, s32);
extern s32 fn_800203E4(s32);
extern f32 fn_800317AC(s32, f32, f32, f32);
extern s32 fn_80031848(s32, s32, s16, s32);
extern void fn_800319F0(f32 *, f32 *, void *, f32);
extern void fn_8003CFD0(void *, u8 *);
extern void fn_800CF3D0(u8 *, s16, u8 *, void *, s32, f32);
extern void fn_800D1780(void *, u32, u32, u32, u32, s32);
extern void fn_800D22B4(void *, f32, f32);
extern void fn_800D23DC(void *, f32);
extern void fn_800D24DC(void *, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800FE83C(s32, s32, f32, f32, f32);
extern void fn_8015E874(void *, void *, void *);
extern void fn_8015E8A8(void *, void *, void *);
extern void fn_8015E8DC(void *, void *, f32);
extern f32 fn_8015E904(void *, void *);
extern f32 fn_8015ECE4(void *);

void fn_13_7154(u8 *arg0) {
    u32 *var_r31;
    s32 var_r28;
    s16 temp_r29;
    f32 temp_f3;
    f32 temp_f1;
    u8 *var_r29;
    u8 *var_r31_2;
    s32 var_r27;
    void *temp_r5;
    u32 *temp_r3;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r7;

    volatile u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp10 (*(u32* *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(u32* *)(sp_frame + 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0xc))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1c))
#define arg_sp30 (*(s32 *)(sp_frame + 0x20))
#define arg_sp34 (*(s32 *)(sp_frame + 0x24))
#define arg_sp38 (*(M2C_UNK *)(sp_frame + 0x28))
#define arg_sp40 (*(u32* *)(sp_frame + 0x30))
#define arg_sp44 (*(s32 *)(sp_frame + 0x34))
#define arg_sp48 (*(u32* *)(sp_frame + 0x38))
#define arg_sp4C (*(s32 *)(sp_frame + 0x3c))
#define arg_sp50 (*(u32* *)(sp_frame + 0x40))
#define arg_sp54 (*(s32 *)(sp_frame + 0x44))
#define arg_sp58 (*(u32* *)(sp_frame + 0x48))
#define arg_sp5C (*(s32 *)(sp_frame + 0x4c))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x58))
#define arg_sp70 (*(f32 *)(sp_frame + 0x60))
#define arg_sp74 (*(f32 *)(sp_frame + 0x64))
#define arg_sp78 (*(f32 *)(sp_frame + 0x68))
#define arg_sp7C (*(f32 *)(sp_frame + 0x6c))
#define arg_sp80 (*(f32 *)(sp_frame + 0x70))
#define arg_sp84 (*(f32 *)(sp_frame + 0x74))
#define arg_sp88 (*(s32 *)(sp_frame + 0x78))
#define arg_sp8C (*(s32 *)(sp_frame + 0x7c))
#define arg_sp90 (*(s32 *)(sp_frame + 0x80))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x90))

    var_r28 = 0;
    var_r31 = M2C_FIELD(arg0, u32 **, 0x100);
    if (var_r31 != NULL && (u32) *var_r31 == (u32) M2C_FIELD(arg0, u32 *, 0x104)) {
        var_r31 = M2C_FIELD(arg0, u32 **, 0x100);
    } else {
        var_r31 = NULL;
    }
    if (var_r31 == NULL) {
        return;
    }
    temp_r29 = M2C_FIELD(arg0, s16 *, 0x16A);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) (M2C_FIELD(arg0, f32 *, 0x164) - lbl_80385B08);
    M2C_FIELD(arg0, u8 *, 0x19C) = 0U;
    M2C_FIELD(arg0, s8 *, 0x19D) = 0;
    switch (M2C_FIELD(arg0, s32 *, 0x34)) {
    case 0:
        switch (M2C_FIELD((u8 *) var_r31, s8 *, temp_r29 + 0x168)) {
        case 1:
            M2C_FIELD(arg0, s32 *, 0x34) = 1;
            break;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x34) = 2;
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        break;
    case 1:
        if (M2C_FIELD(arg0, f32 *, 0x164) <= lbl_13_rodata_6A0) {
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) (lbl_13_rodata_728 * (f32) fn_80020344(-0x64, 0x64));
            M2C_FIELD(arg0, f32 *, 0x184) = (f32) (lbl_13_rodata_728 * (f32) fn_80020344(-0x64, 0x64));
            M2C_FIELD(arg0, f32 *, 0x188) = (f32) (lbl_13_rodata_728 * (f32) fn_80020344(-0x64, 0x64));
            M2C_FIELD(arg0, f32 *, 0x164) = (f32) ((lbl_13_rodata_730 * (f32) fn_800203E4(0x14)) + lbl_13_rodata_72C);
        }
        if ((s32) M2C_FIELD((u8 *) var_r31, u8 *, temp_r29 + 0x168) != 1) {
            M2C_FIELD(arg0, s32 *, 0x34) = 0;
        }
        break;
    case 2:
        M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(((u8 *)&lbl_13_data_160 + (M2C_FIELD(arg0, s16 *, 0x168) * 0xC)), f32 *, 4);
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        /* fallthrough */
    case 3:
        M2C_FIELD(arg0, u8 *, 0x19C) = 1U;
        var_r28 = 0x4000;
        M2C_FIELD(arg0, s8 *, 0x19D) = 1;
        if (M2C_FIELD(arg0, f32 *, 0x164) <= lbl_13_rodata_6A0) {
            fn_13_2560(arg0, arg0 + 0x80, M2C_FIELD(arg0, s16 *, 0xF6));
            fn_800CF3D0((u8 *) arg0, (s16) M2C_FIELD(arg0, s16 *, 0xF6), arg0 + 0x40, &lbl_802A2B50, 1, lbl_13_rodata_6BC);
            M2C_FIELD(arg0, s32 *, 0x34) = 4;
            M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_13_rodata_6A4;
        }
        break;
    case 4:
        M2C_FIELD(arg0, s8 *, 0x19D) = 1;
        var_r28 = 0x4000;
        if (M2C_FIELD(arg0, f32 *, 0x164) <= lbl_13_rodata_6A0) {
            M2C_FIELD(arg0, s32 *, 0x34) = 0;
        }
        break;
    }
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 8);
    fn_8015E874(arg0 + 0x120, (u8 *) var_r31 + ((temp_r29 * 0xC) + 0x120), arg0 + 0x180);
    M2C_FIELD(arg0, f32 *, 0x14C) = fn_800317AC(0x1AE, M2C_FIELD(arg0, f32 *, 0x14C), M2C_FIELD(arg0, f32 *, 0x150), lbl_13_rodata_6A0);
    M2C_FIELD(arg0, f32 *, 0x154) = fn_800317AC(0x1AE, M2C_FIELD(arg0, f32 *, 0x154), M2C_FIELD(arg0, f32 *, 0x158), lbl_13_rodata_6A0);
    fn_8015E8A8(&arg_sp70, arg0 + 0x120, arg0 + 0x110);
    var_r29 = arg0 + 0x130;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x14C) * lbl_80385B08;
    arg_sp70 *= temp_f3;
    arg_sp74 *= temp_f3;
    arg_sp78 *= temp_f3;
    fn_8015E8A8(&arg_sp7C, arg0 + 0x140, var_r29);
    fn_8015E874(&arg_sp7C, &arg_sp7C, &arg_sp70);
    temp_f1 = fn_8015ECE4(&arg_sp7C);
    if (temp_f1 > M2C_FIELD(arg0, f32 *, 0x154)) {
        fn_8015E8DC(&arg_sp7C, &arg_sp7C, (f32) (M2C_FIELD(arg0, f32 *, 0x154) / temp_f1));
    }
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) (M2C_FIELD(arg0, f32 *, 0x130) + arg_sp7C);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) (M2C_FIELD(arg0, f32 *, 0x134) + arg_sp80);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) (M2C_FIELD(arg0, f32 *, 0x138) + arg_sp84);
    fn_8015E8DC(&arg_sp7C, var_r29, lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + arg_sp7C);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + arg_sp80);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + arg_sp84);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x110);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x118);
    temp_r5 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if (temp_r5 != NULL && *((u32 *) temp_r5) == (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {
        temp_r5 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    } else {
        temp_r5 = NULL;
    }
    if (temp_r5 != NULL) {
        fn_8015E8A8(&arg_spA0, (u8 *) temp_r5 + 0x80, arg0 + 0x110);
        fn_800319F0((f32 *) (arg0 + 0x90), (f32 *) (arg0 + 0x94), &arg_spA0, fn_8015E904(&arg_spA0, &arg_spA0));
    }
    var_r29 = arg0;
    var_r31_2 = arg0;
    var_r27 = 0;
    do {
        var_r27 += 1;
        M2C_FIELD(var_r31_2, s32 *, 0x16C) = fn_80031848(M2C_FIELD(var_r31_2, s32 *, 0x16C), var_r28, (s32) M2C_FIELD(var_r29, s16 *, 0x178), 0);
        var_r29 += 2;
        var_r31_2 += 4;
    } while (var_r27 < 3);
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        fn_800D335C(&arg_sp68, 0, 0, 0x222U, (void *) (arg0 + 0x80), 0U, 0U, 1, lbl_13_rodata_6D0);
        fn_8003CFD0(&lbl_802B2900, arg0);
        return;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x19C) == 0) {
        goto block_58;
    }
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x194);
    var_r4 = 0;
    if (temp_r3 != NULL && (u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        goto block_66;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x164) > lbl_13_rodata_6A0)) {
        goto block_66;
    }
    arg_sp88 = M2C_FIELD(&lbl_13_rodata_3FC, s32 *, 0);
    arg_sp8C = M2C_FIELD(&lbl_13_rodata_3FC, s32 *, 4);
    arg_sp90 = M2C_FIELD(&lbl_13_rodata_3FC, s32 *, 8);
    fn_800D335C(&arg_sp60, arg0 + 0x194, arg0, 0x49U, &arg_sp88, 0U, 0U, 1, lbl_13_rodata_6A0);
    arg_sp58 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp5C = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D2EF8(&arg_sp58, (void *) (arg0 + 0x40));
    arg_sp50 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp54 = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D24DC(&arg_sp50, (f32) (lbl_13_rodata_734 / M2C_FIELD(arg0, f32 *, 0x164)));
    arg_sp48 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp4C = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D22B4(&arg_sp48, lbl_13_rodata_6A0, (f32) (lbl_13_rodata_6BC / M2C_FIELD(arg0, f32 *, 0x164)));
    arg_sp40 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp44 = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D1780(&arg_sp40, 0xFFU, 0x64U, 0xDCU, 0xFFU, -1);
    temp_r5 = M2C_FIELD(arg0, u32 **, 0x194);
    var_r4_2 = 0;
    if (temp_r5 != NULL && *((u32 *) temp_r5) == (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        var_r4_2 = 1;
    }
    if (var_r4_2 == 0) {
        goto block_66;
    }
    var_r7 = 0;
    if (temp_r5 != NULL && *((u32 *) temp_r5) == (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        var_r7 = 1;
    }
    if (var_r7 != 0) {
        temp_r5 = M2C_FIELD(arg0, u32 **, 0x194);
    } else {
        temp_r5 = NULL;
    }
    fn_800D335C(&arg_sp38, &lbl_80386170, temp_r5, 0x260U, &arg_sp88, 0U, 0U, 1, lbl_13_rodata_6D0);
    arg_sp30 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2EF8(&arg_sp30, (void *) (arg0 + 0x40));
    arg_sp28 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp2C = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D32DC(&arg_sp28, 1, lbl_13_rodata_6A0, lbl_13_rodata_728);
    arg_sp20 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D23DC(&arg_sp20, (f32) (lbl_13_rodata_738 / M2C_FIELD(arg0, f32 *, 0x164)));
    goto block_66;
block_58:
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x194);
    var_r4_3 = 0;
    if (temp_r3 != NULL && (u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        var_r4_3 = 1;
    }
    if (!var_r4_3) {
        goto block_66;
    }
    arg_sp18 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp1C = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D23DC(&arg_sp18, lbl_13_rodata_6D0);
    { u32 *p = M2C_FIELD(arg0, u32 **, 0x194); u32 e = M2C_FIELD(arg0, u32 *, 0x198);
      arg_sp10 = p; arg_sp14 = e; }
    fn_800D32DC(&arg_sp10, 0, lbl_13_rodata_6A0, lbl_13_rodata_73C);
    M2C_FIELD(arg0, u32 **, 0x194) = NULL;
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x194);
    M2C_FIELD(arg0, u32 *, 0x198) = (temp_r3 != NULL) ? *temp_r3 : -1U;
block_66:
    fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 2, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88));
}
