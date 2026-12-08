#include "types.h"

__declspec(section ".data") extern u8 lbl_80214DDC[];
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

typedef struct { u32 w[12]; } Blk12;
typedef struct { f32 v[12]; } Flt12;

u32 fn_800D37E8(void);
u32 fn_8001DB04(u32);
void fn_800E385C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[208] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp14 (*(s16 *)(sp_frame + 0x4))
#define arg_sp18 (*(u16 *)(sp_frame + 0x8))
#define arg_sp1C (*(s16 *)(sp_frame + 0xC))
#define arg_sp20 (*(u16 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(s32 *)(sp_frame + 0x20))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x24))
#define arg_sp3C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame + 0x38))
#define arg_sp4C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp60 (*(s32 *)(sp_frame + 0x50))
#define arg_sp64 (*(s32 *)(sp_frame + 0x54))
#define arg_sp68 (*(s32 *)(sp_frame + 0x58))
#define arg_sp70 (*(f32 *)(sp_frame + 0x60))
#define arg_sp74 (*(f32 *)(sp_frame + 0x64))
#define arg_sp78 (*(f32 *)(sp_frame + 0x68))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_sp98 (*(f32 *)(sp_frame + 0x88))
#define arg_sp9C (*(f32 *)(sp_frame + 0x8C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x90))
#define arg_spA4 (*(f32 *)(sp_frame + 0x94))
#define arg_spA8 (*(f32 *)(sp_frame + 0x98))
#define arg_spAC (*(f32 *)(sp_frame + 0x9C))
#define arg_spB0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spB4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spB8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spBC (*(f32 *)(sp_frame + 0xAC))
#define arg_spC0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spCC (*(f32 *)(sp_frame + 0xBC))
#define arg_spD0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spDC (*(f32 *)(sp_frame + 0xCC))

    u8 *var_r27;
    f32 temp_f0;
    f32 temp_f31;
    f32 temp_f2;
    f32 var_f3;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f4;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f1;
    s32 var_r26;
    u32 *temp_r3_3;
    u32 *temp_r3_5;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 var_r0;
    u32 var_r26_2;
    u32 var_r28;
    u8 var_r4;
    u8 *temp_r3;

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_803895A8) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + (lbl_803895AC + ((lbl_803895B0 * (f32) fn_801F9500()) / lbl_803895B4)));
        {
            u32 t0 = *(u32 *)((u8 *)&lbl_802D270C + 0x0);
            u32 t1 = *(u32 *)((u8 *)&lbl_802D270C + 0x4);
            u32 t2 = *(u32 *)((u8 *)&lbl_802D270C + 0x8);
            u32 t3 = *(u32 *)((u8 *)&lbl_802D270C + 0xC);
            u32 t4 = *(u32 *)((u8 *)&lbl_802D270C + 0x10);
            u32 t5 = *(u32 *)((u8 *)&lbl_802D270C + 0x14);
            u32 t6 = *(u32 *)((u8 *)&lbl_802D270C + 0x18);
            u32 t7 = *(u32 *)((u8 *)&lbl_802D270C + 0x1C);
            u32 t8 = *(u32 *)((u8 *)&lbl_802D270C + 0x20);
            u32 t9 = *(u32 *)((u8 *)&lbl_802D270C + 0x24);
            u32 t10 = *(u32 *)((u8 *)&lbl_802D270C + 0x28);
            u32 t11 = *(u32 *)((u8 *)&lbl_802D270C + 0x2C);
            *(u32 *)(sp_frame + 0xA4) = t1;
            *(u32 *)(sp_frame + 0xA8) = t2;
            *(u32 *)(sp_frame + 0xAC) = t3;
            *(u32 *)(sp_frame + 0xB0) = t4;
            *(u32 *)(sp_frame + 0xB4) = t5;
            *(u32 *)(sp_frame + 0xB8) = t6;
            *(u32 *)(sp_frame + 0xBC) = t7;
            *(u32 *)(sp_frame + 0xC0) = t8;
            *(u32 *)(sp_frame + 0xC4) = t9;
            *(u32 *)(sp_frame + 0xC8) = t10;
            *(u32 *)(sp_frame + 0xCC) = t11;
            *(u32 *)(sp_frame + 0xA0) = t0;
        }
        if (fn_800D37E8() == 0) {
            temp_r3 = (unsigned char *) (fn_8003E944(0));
            if (temp_r3 != NULL) {
                {
                    f32 f11v = *(f32 *)((u8 *)temp_r3 + 0x108);
                    f32 f10v = *(f32 *)((u8 *)temp_r3 + 0x104);
                    f32 f9v = *(f32 *)((u8 *)temp_r3 + 0x100);
                    f32 f8v = *(f32 *)((u8 *)temp_r3 + 0xF8);
                    f32 f7v = *(f32 *)((u8 *)temp_r3 + 0xF4);
                    f32 f6v = *(f32 *)((u8 *)temp_r3 + 0xF0);
                    f32 f5v = *(f32 *)((u8 *)temp_r3 + 0xE8);
                    f32 f4v = *(f32 *)((u8 *)temp_r3 + 0xE4);
                    f32 f3v = *(f32 *)((u8 *)temp_r3 + 0xE0);
                    f32 f2v = *(f32 *)((u8 *)temp_r3 + 0xD8);
                    f32 f1v = *(f32 *)((u8 *)temp_r3 + 0xD4);
                    f32 f0v = *(f32 *)((u8 *)temp_r3 + 0xD0);
                    *(f32 *)(sp_frame + 0xA0) = f0v;
                    *(f32 *)(sp_frame + 0xA4) = f1v;
                    *(f32 *)(sp_frame + 0xA8) = f2v;
                    *(f32 *)(sp_frame + 0xAC) = f3v;
                    *(f32 *)(sp_frame + 0xB0) = f4v;
                    *(f32 *)(sp_frame + 0xB4) = f5v;
                    *(f32 *)(sp_frame + 0xB8) = f6v;
                    *(f32 *)(sp_frame + 0xBC) = f7v;
                    *(f32 *)(sp_frame + 0xC0) = f8v;
                    *(f32 *)(sp_frame + 0xC4) = f9v;
                    *(f32 *)(sp_frame + 0xC8) = f10v;
                    *(f32 *)(sp_frame + 0xCC) = f11v;
                }
            }
        } else {
            fn_800B0F14(&arg_sp70, &arg_sp60, &arg_sp10);
            arg_sp1C = (s16) arg_sp60;
            *(s16 *)(sp_frame + 0x0E) = (s16) arg_sp64;
            arg_sp20 = (s16) arg_sp68;
            fn_800139B8((s32) &arg_spB0, (s32) &arg_sp1C, 0, 0);
  arg_spD4 = arg_sp70;
             arg_spD8 = arg_sp74;
            arg_spDC = arg_sp78;
        }
        temp_f31 = lbl_803895A8 + ((lbl_803895B8 * (f32) fn_801F9500()) / lbl_803895B4);
        temp_f5 = lbl_803895C0 * (f32) fn_801F9500();
        arg_sp14 = 0;
        arg_sp18 = (s16) ((lbl_803895C4 * temp_f31) / lbl_803895B8);
        *(s16 *)(sp_frame + 0x06) = (s16) ((lbl_803895C4 * (lbl_803895BC + (temp_f5 / lbl_803895B4))) / lbl_803895B8);
        fn_800139B8((s32) &arg_sp80, (s32) &arg_sp14, 0, 0);
        fn_800134B4((void *)(sp_frame + 0x70), (void *)(sp_frame + 0x70), (void *)(sp_frame + 0xA0));
        var_f3 = lbl_803895A8;
        temp_f1 = arg_sp98 * arg_sp98;
        temp_f0 = arg_sp9C * arg_sp9C;
        temp_f2 = arg_spA0 * arg_spA0;
        temp_f0 = temp_f1 + temp_f0;
        temp_f0 = temp_f2 + temp_f0;
        if (temp_f0 != var_f3) {
            var_f3 = (f32) __frsqrte(temp_f0);
        }
        temp_f9 = arg_spA0 * var_f3;
        temp_f8 = arg_sp9C * var_f3;
        temp_f7 = arg_sp98 * var_f3;
        arg_sp44 = temp_f7;
        arg_sp48 = temp_f8;
        arg_sp4C = temp_f9;
        temp_f6 = (f32) (temp_f8 * (f64) lbl_803895C8);
        temp_f4 = (f32) (temp_f9 * (f64) lbl_803895C8);
        temp_f2 = (f32) (temp_f7 * (f64) lbl_803895C8);
        arg_spA8 = arg_spA8 + temp_f6;
        arg_spA4 = arg_spA4 + temp_f2;
        arg_spAC = arg_spAC + temp_f4;
        fn_800D335C((u32) &arg_sp34, (u32) &lbl_80386170, 0U, 0x180U, 0U, 0U, 0U, 1U, lbl_803895D4 * (lbl_803895C8 * (lbl_803895CC + ((lbl_803895D0 * (f32) fn_801F9500()) / lbl_803895B4))));
        arg_sp2C = lbl_80386170;
        arg_sp30 = lbl_80386174;
        fn_800D2B1C((u32) &arg_sp2C, (u32) &arg_sp80);
        arg_sp24 = lbl_80386170;
        arg_sp28 = lbl_80386174;
        fn_800D214C(&arg_sp24, 0);
    }
    if (fn_800D37E8() == 0) {
        temp_r3_2 = fn_8001DB04(0U);
        if (temp_r3_2) {
            var_r28 = arg0;
            var_r27 = lbl_80214DDC;
            var_r26 = 0;
            do {
                temp_r3_3 = M2C_FIELD(var_r28, u32 **, 0x40);
                var_r4 = 0;
                if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(var_r28, u32 *, 0x44))) {
                    var_r4 = 1;
                }
                if ((var_r4 == 0)) {
                    temp_f1 = M2C_FIELD(var_r27, f32 *, 4) - M2C_FIELD(temp_r3_2, f32 *, 0x84);
                    temp_f3 = M2C_FIELD(var_r27, f32 *, 0) - M2C_FIELD(temp_r3_2, f32 *, 0x80);
                    temp_f2 = M2C_FIELD(var_r27, f32 *, 8) - M2C_FIELD(temp_r3_2, f32 *, 0x88);
                    if (!((((temp_f1 * temp_f1) + (temp_f3 * temp_f3)) + (temp_f2 * temp_f2)) > lbl_803895D8)) {
                        temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xAC);
                        if (temp_r3_4 != 0) {
                            fn_800E8EEC((s32) temp_r3_4, var_r26, (s32) var_r27, (s32) (var_r27 + 0xC));
                            M2C_FIELD(var_r28, u32 **, 0x40) = (u32 *) temp_r3_4;
                            temp_r3_5 = M2C_FIELD(var_r28, u32 **, 0x40);
                            if (temp_r3_5 != NULL) {
                                var_r0 = *temp_r3_5;
                            } else {
                                var_r0 = -1U;
                            }
                            M2C_FIELD(var_r28, u32 *, 0x44) = var_r0;
                        }
                    }
                }
                var_r26 += 1;
                var_r27 += 0x14;
                var_r28 += 8;
            } while (var_r26 < 0x13);
        }
    } else if ((fn_800D37E8() != 0) && ((u32) M2C_FIELD(arg0, u32 *, 0xD8) == 0U)) {
        var_r26_2 = 0;
        while (fn_8006F028(0x3EU, var_r26_2, (u32) &arg_sp50, (u32) &arg_sp3C) != -1) {
            temp_r3_6 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xAC);
            if (temp_r3_6 != 0) {
                fn_800E8EEC((s32) temp_r3_6, (s32) var_r26_2, &arg_sp50, (s32) &arg_sp3C);
            }
            var_r26_2 += 1;
        }
        M2C_FIELD(arg0, u32 *, 0xD8) = 1U;
    }
}
