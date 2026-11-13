#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80214DDC;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D270C;
extern f32 lbl_80385B08;
extern s32 lbl_80386170;
extern s32 lbl_80386174;
extern const f32 lbl_803895A8;
extern const f32 lbl_803895AC;
extern const f32 lbl_803895B0;
extern const f32 lbl_803895B4;
extern f32 lbl_803895B8;
extern const f32 lbl_803895BC;
extern const f32 lbl_803895C0;
extern f32 lbl_803895C4;
extern f32 lbl_803895C8;
extern const f32 lbl_803895CC;
extern f32 lbl_803895D0;
extern const f32 lbl_803895D4;
extern const f32 lbl_803895D8;

u32 fn_800E385C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp14 (*(s16 *)(sp_frame - 0xC))
#define arg_sp18 (*(u16 *)(sp_frame - 0x8))
#define arg_sp1C (*(s16 *)(sp_frame - 0x4))
#define arg_sp20 (*(u16 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp3C (*(M2C_UNK *)(sp_frame + 0x1C))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spCC (*(f32 *)(sp_frame + 0xAC))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spDC (*(f32 *)(sp_frame + 0xBC))

    M2C_UNK *var_r0;
    M2C_UNK *var_r27;
    M2C_UNK *var_r3_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f3;
    s32 var_r26;
    u32 temp_r3_2;
    u32 var_r26_2;
    u32 var_r28;
    u32 var_r3;
    u8 var_r4;
    u8 *temp_r3;

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_803895A8) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + (lbl_803895AC + ((lbl_803895B0 * (f32) fn_801F9500()) / lbl_803895B4)));
        arg_spB0 = M2C_FIELD(&lbl_802D270C, f32 *, 0);
        arg_spB4 = M2C_FIELD(&lbl_802D270C, f32 *, 4);
        arg_spB8 = M2C_FIELD(&lbl_802D270C, f32 *, 8);
        arg_spBC = M2C_FIELD(&lbl_802D270C, f32 *, 0xC);
        arg_spC0 = M2C_FIELD(&lbl_802D270C, f32 *, 0x10);
        arg_spC4 = M2C_FIELD(&lbl_802D270C, f32 *, 0x14);
        arg_spC8 = M2C_FIELD(&lbl_802D270C, f32 *, 0x18);
        arg_spCC = M2C_FIELD(&lbl_802D270C, f32 *, 0x1C);
        arg_spD0 = M2C_FIELD(&lbl_802D270C, f32 *, 0x20);
        arg_spD4 = M2C_FIELD(&lbl_802D270C, f32 *, 0x24);
        arg_spD8 = M2C_FIELD(&lbl_802D270C, f32 *, 0x28);
        arg_spDC = M2C_FIELD(&lbl_802D270C, f32 *, 0x2C);
        if (fn_800D37E8() == 0) {
            temp_r3 = (unsigned char *) (fn_8003E944(0));
            if (temp_r3 != NULL) {
                arg_spB0 = M2C_FIELD(temp_r3, f32 *, 0xD0);
                arg_spB4 = M2C_FIELD(temp_r3, f32 *, 0xD4);
                arg_spB8 = M2C_FIELD(temp_r3, f32 *, 0xD8);
                arg_spBC = M2C_FIELD(temp_r3, f32 *, 0xE0);
                arg_spC0 = M2C_FIELD(temp_r3, f32 *, 0xE4);
                arg_spC4 = M2C_FIELD(temp_r3, f32 *, 0xE8);
                arg_spC8 = M2C_FIELD(temp_r3, f32 *, 0xF0);
                arg_spCC = M2C_FIELD(temp_r3, f32 *, 0xF4);
                arg_spD0 = M2C_FIELD(temp_r3, f32 *, 0xF8);
                arg_spD4 = M2C_FIELD(temp_r3, f32 *, 0x100);
                arg_spD8 = M2C_FIELD(temp_r3, f32 *, 0x104);
                arg_spDC = M2C_FIELD(temp_r3, f32 *, 0x108);
            }
        } else {
            fn_800B0F14(&arg_sp70, &arg_sp60, &arg_sp10);
            arg_sp1C = (s16) arg_sp60;
            arg_sp1C = (s16) arg_sp64;
            arg_sp20 = (s16) arg_sp68;
            fn_800139B8((s32) &arg_spB0, (s32) &arg_sp1C, 0, 0);
            arg_spD8 = arg_sp74;
            arg_spD4 = arg_sp70;
            arg_spDC = arg_sp78;
        }
        temp_f31 = lbl_803895A8 + ((lbl_803895B8 * (f32) fn_801F9500()) / lbl_803895B4);
        temp_f5 = lbl_803895C0 * (f32) fn_801F9500();
        arg_sp14 = 0;
        arg_sp18 = (s16) ((lbl_803895C4 * temp_f31) / lbl_803895B8);
        arg_sp14 = (s16) ((lbl_803895C4 * (lbl_803895BC + (temp_f5 / lbl_803895B4))) / lbl_803895B8);
        fn_800139B8((s32) &arg_sp80, (s32) &arg_sp14, 0, 0);
        fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_f3 = lbl_803895A8;
        temp_f0 = (arg_spA0 * arg_spA0) + ((arg_sp98 * arg_sp98) + (arg_sp9C * arg_sp9C));
        if (temp_f0 != var_f3) {
            var_f3 = (f32) __frsqrte(temp_f0);
        }
        temp_f9 = arg_spA0 * var_f3;
        temp_f8 = arg_sp9C * var_f3;
        temp_f7 = arg_sp98 * var_f3;
        arg_sp44 = temp_f7;
        arg_sp48 = temp_f8;
        arg_sp4C = temp_f9;
        arg_spA8 += (f32) temp_f8 * lbl_803895C8;
        arg_spA4 += (f32) temp_f7 * lbl_803895C8;
        arg_spAC += (f32) temp_f9 * lbl_803895C8;
        fn_800D335C((u32) &arg_sp34, (u32) &lbl_80386170, 0U, 0x180U, 0U, 0U, 0U, 1U, lbl_803895D4 * (lbl_803895C8 * (lbl_803895CC + ((lbl_803895D0 * (f32) fn_801F9500()) / lbl_803895B4))));
        arg_sp2C = lbl_80386170;
        arg_sp30 = lbl_80386174;
        fn_800D2B1C((u32) &arg_sp2C, (u32) &arg_sp80);
        arg_sp24 = lbl_80386170;
        arg_sp28 = lbl_80386174;
        fn_800D214C(&arg_sp24, 0);
    }
    if (fn_800D37E8() == 0) {
        var_r3 = fn_8001DB04(0U);
        if (var_r3 != 0) {
            var_r28 = arg0;
            var_r27 = &lbl_80214DDC;
            var_r26 = 0;
            do {
                var_r3_2 = M2C_FIELD(var_r28, M2C_UNK **, 0x40);
                var_r4 = 0;
                if (var_r3_2 != NULL) {
                    var_r3_2 = (int *) (*var_r3_2);
                    if (var_r3_2 == (M2C_UNK *) M2C_FIELD(var_r28, M2C_UNK **, 0x44)) {
                        var_r4 = 1;
                    }
                }
                if (var_r4 == 0) {
                    temp_f1 = M2C_FIELD(var_r27, f32 *, 4) - M2C_FIELD(var_r3, f32 *, 0x84);
                    temp_f3 = M2C_FIELD(var_r27, f32 *, 0) - M2C_FIELD(var_r3, f32 *, 0x80);
                    temp_f2 = M2C_FIELD(var_r27, f32 *, 8) - M2C_FIELD(var_r3, f32 *, 0x88);
                    if (!(((temp_f2 * temp_f2) + ((temp_f3 * temp_f3) + (temp_f1 * temp_f1))) > lbl_803895D8)) {
                        var_r3_2 = (int *) (fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xAC));
                        if (var_r3_2 != NULL) {
                            fn_800E8EEC((s32) var_r3_2, var_r26, var_r27, (s32) (var_r27 + 0xC));
                            M2C_FIELD(var_r28, M2C_UNK **, 0x40) = var_r3_2;
                            var_r3_2 = M2C_FIELD(var_r28, M2C_UNK **, 0x40);
                            if (var_r3_2 != NULL) {
                                var_r0 = (int *) (*var_r3_2);
                            } else {
                                var_r0 = (M2C_UNK *)-1U;
                            }
                            M2C_FIELD(var_r28, M2C_UNK **, 0x44) = var_r0;
                        }
                    }
                }
                var_r26 += 1;
                var_r27 += 0x14;
                var_r28 += 8;
            } while (var_r26 < 0x13);
            return (u32) var_r3_2;
        }
        /* Duplicate return node #31. Try simplifying control flow for better match */
        return var_r3;
    }
    var_r3 = fn_800D37E8();
    if (var_r3 != 0) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0xD8) == 0U) {
            var_r26_2 = 0;
loop_29:
            var_r3 = fn_8006F028(0x3EU, var_r26_2, (u32) &arg_sp50, (u32) &arg_sp3C);
            if ((s32) var_r3 != -1) {
                temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xAC);
                if (temp_r3_2 != 0) {
                    fn_800E8EEC((s32) temp_r3_2, (s32) var_r26_2, &arg_sp50, (s32) &arg_sp3C);
                }
                var_r26_2 += 1;
                goto loop_29;
            }
            M2C_FIELD(arg0, u32 *, 0xD8) = 1U;
        }
    }
    return var_r3;
}
