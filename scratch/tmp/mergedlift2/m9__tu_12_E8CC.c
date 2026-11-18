#include "types.h"
extern u32 lbl_12_bss_28;
extern u8 lbl_12_bss_2C;
extern u32 lbl_12_data_3D8[9];
extern u32 lbl_12_rodata_6E8;
extern u32 lbl_12_rodata_6EC;
extern u32 lbl_12_rodata_6F0;
extern u32 lbl_12_rodata_6F4;
extern u32 lbl_12_rodata_700;
extern u32 lbl_12_rodata_704;
extern u32 lbl_12_rodata_708;
extern u32 lbl_12_rodata_70C;
extern u32 lbl_12_rodata_710;
extern u32 lbl_12_rodata_714;
extern u32 lbl_12_rodata_718;
extern u32 lbl_12_rodata_71C;
extern u32 lbl_12_rodata_724;
extern f64 lbl_12_rodata_728;
extern u32 lbl_802A2B60[107];
extern u32 lbl_802A2D20[55];
extern f64 lbl_802B2900[16];
extern u32 lbl_80385B08;

void *fn_12_EC9C(); /* static */
extern void fn_12_EF94(); /* static */

void fn_12_E8CC(u8 *arg0) {
    f32 __m2c_bw1;
    u8 sp_frame[288] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(M2C_UNK *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spF0 (*(s32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(s32 *)(sp_frame + 0xD8))
#define arg_sp13C (*(s32 *)(sp_frame + 0x11C))
#define arg_sp140 (*(f32 *)(sp_frame + 0x120))

    f32 temp_f1;
    s32 var_r4;
    s8 var_r29;
    u8 temp_r5;
    u8 *temp_r3;

    fn_80106FBC(&arg_spD0);
    arg_spF0 *= -1;
    arg_spF4 += 0x8000;
    arg_spF8 *= -1;
    temp_r5 = M2C_FIELD(arg0, u8 *, 0x10E);
    if ((s8) temp_r5 != 0) {
        var_r4 = -1;
        if ((s8) temp_r5 == 1) {
            var_r4 = 1;
        }
        M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (((*( f32 *)(void *)&(lbl_12_rodata_6E8)) * (*( f32 *)(void *)&(lbl_80385B08)) * (f32) var_r4) + (f32) M2C_FIELD(arg0, s32 *, 0x11C));
        arg_spF8 += M2C_FIELD(arg0, s32 *, 0x11C);
    }
    M2C_FIELD(arg0, s32 *, 0x90) = arg_spF0;
    M2C_FIELD(arg0, s32 *, 0x94) = arg_spF4;
    M2C_FIELD(arg0, s32 *, 0x98) = arg_spF8;
    arg_sp14 = arg_sp13C;
    arg_sp10 = arg_sp140;
    if (fn_800F9BA4((u32) &arg_sp14, (u32) &arg_sp10, 0U, 1U, (*( f32 *)(void *)&(lbl_12_rodata_6EC))) == 0) {
        fn_80106DE0((s32) &arg_spD0, arg_sp14);
        M2C_FIELD(arg0, f32 *, 0x80) = arg_spD0;
        M2C_FIELD(arg0, f32 *, 0x84) = arg_spD4;
        M2C_FIELD(arg0, f32 *, 0x88) = arg_spD8;
    } else {
        temp_f1 = (*( f32 *)(void *)&(lbl_12_rodata_6F0));
        arg_sp28 = (*( f32 *)(void *)&(lbl_12_rodata_6F4));
        arg_sp20 = temp_f1;
        arg_sp24 = temp_f1;
        fn_80106FBC(&arg_sp50);
        arg_sp18 = (s16) arg_sp70;
        arg_sp18 = (s16) arg_sp74;
        arg_sp1C = (s16) arg_sp78;
        fn_8001295C((s32) &arg_sp2C, (s32) &arg_sp18, 5);
        fn_800131C4(arg0 + 0x80, &arg_sp20, &arg_sp2C);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (arg_sp50 + M2C_FIELD(arg0, f32 *, 0x80));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (arg_sp54 + M2C_FIELD(arg0, f32 *, 0x84));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (arg_sp58 + M2C_FIELD(arg0, f32 *, 0x88));
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x10F) != 0) && ((s8) M2C_FIELD(arg0, u16 *, 8) == 0)) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x110) == 0) {
            fn_8010E1E4((u32) (arg0 + 0x120), 0xAU, 1U);
            lbl_802A2D20[3] += 0xA;
        }
        M2C_FIELD(arg0, u8 *, 0x110) = 0U;
        M2C_FIELD(arg0, u8 *, 0x10E) = (u8) (M2C_FIELD(arg0, u8 *, 0x10E) + 1);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x10E) >= 3) {
            M2C_FIELD(arg0, u8 *, 0x10E) = 0U;
        }
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x113) != 0) && ((u16) M2C_FIELD(arg0, u16 *, 8) == 0)) {
        fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
        return;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x111) != 0) && ((u16) M2C_FIELD(arg0, u16 *, 8) == 0)) {
        M2C_FIELD(arg0, u8 *, 0x111) = 0U;
    }
    if ((s16) M2C_FIELD(lbl_802A2B60, s16 *, 0x18) <= 0) {
        M2C_FIELD(arg0, u8 *, 0x111) = 1U;
        M2C_FIELD(arg0, u8 *, 0x113) = 1U;
    }
    fn_80106FBC(&arg_spD0);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x112) != 0) {
        if ((arg_sp13C >= (s16) M2C_FIELD(arg0, s16 *, 0x114)) && (arg_sp140 >= M2C_FIELD(arg0, f32 *, 0x118))) {
            M2C_FIELD(arg0, u8 *, 0x111) = 1U;
            M2C_FIELD(arg0, u8 *, 0x113) = 1U;
        }
    } else if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
        M2C_FIELD(arg0, u8 *, 0x111) = 1U;
        M2C_FIELD(arg0, u8 *, 0x113) = 1U;
    } else if ((s32) (arg_sp13C - M2C_FIELD(arg0, s16 *, 0x10C)) > 4) {
        M2C_FIELD(arg0, u8 *, 0x111) = 1U;
        M2C_FIELD(arg0, u8 *, 0x113) = 1U;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0x111) == 0) && ((u16) M2C_FIELD(arg0, u16 *, 8) == 0)) {
        var_r29 = 0;
        do {
            temp_r3 = fn_12_EC9C(arg0, var_r29, (s8) M2C_FIELD(arg0, u8 *, 0x10E));
            if (temp_r3 != NULL) {
                M2C_FIELD(temp_r3, s8 *, 0xFE) = 1;
            }
            var_r29 += 1;
        } while (var_r29 < 6);
        M2C_FIELD(arg0, u8 *, 0x10F) = (u8) (M2C_FIELD(arg0, u8 *, 0x10F) + 1);
    }
}

void *fn_12_EC9C(s32 arg0, s8 arg1, s8 arg2, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp50, f32 arg_sp5C, f32 arg_sp60, f32 arg_sp64, f32 arg_sp68) {
    f32 temp_f3;
    f32 var_f0;
    s8 temp_r0;
    u32 temp_r3;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((s32) lbl_802B2900, arg0, -1, 0x220);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)));
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x9100;
        M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = fn_801239BC;
        M2C_FIELD(temp_r3, void (**)(void *, void *, s32, s32, s32, M2C_UNK, f32, f32, f32, f32), 0x20) = fn_12_EF94;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x2C) = fn_80123034;
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
        fn_80106FBC(&arg_sp50);
        if (arg1 < 2) {
            arg_sp20 = arg_sp5C;
        } else if (arg1 > 3) {
            arg_sp20 = arg_sp60;
        } else {
            arg_sp20 = (*( f32 *)(void *)&(lbl_12_rodata_6F0));
        }
        if (arg1 & 1) {
            var_f0 = arg_sp68;
        } else {
            var_f0 = arg_sp64;
        }
        arg_sp24 = var_f0;
        temp_r0 = (arg1 + (arg2 * 6)) * 2;
        arg_sp28 = (*( f32 *)(void *)&(lbl_12_rodata_6F4));
        arg_sp30 = 0;
        arg_sp34 = 0;
        arg_sp38 = 0;
        arg_sp1C = 0;
        arg_sp1C = 0;
        arg_sp40 = 0;
        if ((s8) lbl_12_bss_2C == 0) {
            lbl_12_bss_2C = 1;
            lbl_12_bss_28 = (*( f32 *)(void *)&(lbl_12_rodata_700));
        }
        temp_f3 = (*( f32 *)(void *)&(lbl_12_rodata_704));
        M2C_FIELD(temp_r3, f32 *, 0x200) = (f32) (temp_f3 * (f32) (s8) *(lbl_12_data_3D8 + temp_r0) * (*( f32 *)(void *)&(lbl_12_bss_28)));
        M2C_FIELD(temp_r3, f32 *, 0x204) = (f32) (temp_f3 * (f32) (s8) M2C_FIELD((lbl_12_data_3D8 + temp_r0), u8 *, 1) * (*( f32 *)(void *)&(lbl_12_bss_28)));
        M2C_FIELD(temp_r3, f32 *, 0x208) = (*( f32 *)(void *)&(lbl_12_rodata_6F0));
        if (arg2 == 2) {
            arg_sp20 = arg_sp5C;
            arg_sp24 = arg_sp68;
            arg_sp28 = -(((*( f32 *)(void *)&(lbl_12_rodata_708)) * (f32) arg1) + (*( f32 *)(void *)&(lbl_12_rodata_6EC)));
        }
        if (fn_80123238(temp_r3, (u32) &arg_sp10) != 0) {
            M2C_FIELD(temp_r3, u16 *, 0x100) = (u16) (M2C_FIELD(temp_r3, u16 *, 0x100) | 0x80);
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x87E;
            fn_8001F4C0((void *) temp_r3, 0x3C);
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
            M2C_FIELD(temp_r3, s8 *, 0x211) = arg2;
            M2C_FIELD(temp_r3, s8 *, 0x212) = arg1;
            M2C_FIELD(temp_r3, f32 *, 0x20C) = (*( f32 *)(void *)&(lbl_12_rodata_70C));
            M2C_FIELD(temp_r3, f32 *, 0x1F0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x110);
            M2C_FIELD(temp_r3, f32 *, 0x1F4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x114);
            M2C_FIELD(temp_r3, f32 *, 0x1F8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x118);
            M2C_FIELD(temp_r3, s32 *, 0x214) = arg0;
            M2C_FIELD(temp_r3, s32 *, 0x218) = (s32) *arg0;
        } else {
            fn_8003CFD0((u32) lbl_802B2900, temp_r3);
        }
    }
    return (void *) temp_r3;
}

void fn_12_EF94(u8 *arg0, void *arg_sp0, s32 arg_sp10, s32 arg_sp18, s32 arg_sp1C, M2C_UNK arg_sp30, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    u16 temp_r3_2;
    u16 temp_r3_6;
    u32 *temp_r31;
    u32 *temp_r4;
    u32 *temp_r7;
    u32 *temp_r8;
    u8 temp_r3;
    u8 temp_r4_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x214) != temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x218) != (u32) *temp_r4)) {
        fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
        return;
    }
    fn_80106FBC(&arg_sp30);
    temp_r31 = M2C_FIELD(arg0, u32 **, 0x10);
    fn_801243BC(arg0 + 0xE8);
    var_f2 = M2C_FIELD(arg0, f32 *, 0x11C);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (var_f2 + (*( f32 *)(void *)&(lbl_80385B08)));
    if (M2C_FIELD(arg0, f32 *, 0x11C) > (*( f32 *)(void *)&(lbl_12_rodata_710))) {
        M2C_FIELD(arg0, u8 *, 0x213) = 1U;
    }
    temp_r3 = M2C_FIELD(temp_r31, u8 *, 0x111);
    if ((s8) temp_r3 != 0) {
        M2C_FIELD(arg0, u8 *, 0x213) = temp_r3;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x213) != 0) {
        temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x212);
        if ((s8) temp_r4_2 < 2) {
            var_f2_2 = arg_sp3C;
        } else if ((s8) temp_r4_2 > 3) {
            var_f2_2 = arg_sp40;
        } else {
            var_f2_2 = (*( f32 *)(void *)&(lbl_12_rodata_6F0));
        }
        if (temp_r4_2 & 1) {
            var_f3 = arg_sp48;
        } else {
            var_f3 = arg_sp44;
        }
        temp_f1 = (*( f32 *)(void *)&(lbl_12_rodata_714));
        var_f2 = temp_f1 * var_f2_2;
        M2C_FIELD(arg0, f32 *, 0x200) = var_f2;
        M2C_FIELD(arg0, f32 *, 0x204) = (f32) (temp_f1 * var_f3);
        M2C_FIELD(arg0, f32 *, 0x208) = (*( f32 *)(void *)&(lbl_12_rodata_718));
        temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
        if (!(temp_r3_2 & 0x100)) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3_2 | 0x4000);
            M2C_FIELD(temp_r31, s8 *, 0x110) = -1;
        }
    }
    fn_800315D8((u32) (arg0 + 0x80), (u32) (arg0 + 0x200), 0x96U, (*( f32 *)(void *)&(lbl_12_rodata_71C)), var_f2);
    M2C_FIELD(arg0, s16 *, 0x1DC) = 0x4000;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x211) != 0) {
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) -M2C_FIELD(temp_r31, s32 *, 0x11C);
    }
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) (M2C_FIELD(arg0, f32 *, 0x200) - M2C_FIELD(arg0, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x1F4) = (f32) (M2C_FIELD(arg0, f32 *, 0x204) - M2C_FIELD(arg0, f32 *, 0x84));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x208);
    M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) (temp_f1_2 - M2C_FIELD(arg0, f32 *, 0x88));
    __m2c_bw1 = (fn_8015ECE4(temp_f1_2));
    if ((*( f32 *)(void *)&(lbl_12_rodata_6F0)) != (*( f32 *)(void *)&__m2c_bw1)) {
        temp_r3_3 = arg0 + 0x1F0;
        fn_8015E904(temp_r3_3, temp_r3_3);
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x20C);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((temp_f2 * (*( f32 *)(void *)&(lbl_80385B08))) + M2C_FIELD(arg0, f32 *, 0x180));
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x20C);
    if (M2C_FIELD(arg0, f32 *, 0x180) > temp_f1_3) {
        M2C_FIELD(arg0, f32 *, 0x180) = temp_f1_3;
    }
    fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, (*( f32 *)(void *)&(lbl_12_rodata_71C)), temp_f2);
    temp_r3_4 = arg0 + 0x110;
    fn_8015E904(temp_r3_4, temp_r3_4);
    temp_r3_5 = arg0 + 0x110;
    fn_8015E8DC(temp_r3_5, temp_r3_5);
    fn_8008C92C((u32) (arg0 + 0x70), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), (u32) arg0, 6U, 0U);
    temp_r3_6 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_6 & 0x4000) {
        if (temp_r3_6 & 0x2000) {
            M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x120) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
            temp_r8 = M2C_FIELD(arg0, u32 **, 0x10);
            M2C_FIELD(temp_r8, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
            temp_r7 = M2C_FIELD(arg0, u32 **, 0x10);
            M2C_FIELD(temp_r7, f32 *, 0x128) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
            fn_8009145C(0x39U, (u32) (arg0 + 0x70), 0U, 0U, (u32) temp_r7, (u32) temp_r8, (*( f32 *)(void *)&(lbl_12_rodata_724)), (*( f32 *)(void *)&(lbl_12_rodata_6F0)));
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 1U, (u32) (arg0 + 0x70), 0U, 0U, 1U, lbl_12_rodata_728);
            arg_sp20 = arg_sp18;
            arg_sp24 = arg_sp1C;
            arg_sp10 = arg_sp18;
            arg_sp14 = arg_sp1C;
            fn_800D2044(&arg_sp10, 1);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    }
}
