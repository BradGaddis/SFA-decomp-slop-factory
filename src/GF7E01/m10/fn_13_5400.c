#include "types.h"

extern void fn_13_887C();
extern void fn_13_88E8();
extern u8 lbl_13_bss_460[];
extern u8 lbl_13_data_148[];
extern u8 lbl_13_rodata_554[];
extern u8 lbl_13_rodata_56C[];
extern u8 lbl_13_rodata_578[];
extern const f32 lbl_13_rodata_6A0;
extern const f32 lbl_13_rodata_6C0;
extern const f32 lbl_13_rodata_6C4;
extern const f32 lbl_13_rodata_6C8;
extern const f32 lbl_13_rodata_6CC;
extern const f32 lbl_13_rodata_6D0;
extern u8 lbl_80223480[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;

extern void fn_8003CFD0(void *, void *);
extern void fn_800D335C(void *, void *, void *, int, void *, void *, int, int, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D23DC(void *, f32);
extern void fn_8015D214(void *);
extern void fn_8015EAE8(void *, void *);
extern void fn_8015EA1C(void *, void *);
extern u8 *fn_8003D1D4(void *, u32, int, int);
extern void fn_8002010C(void *, int, int);
extern void fn_8001F4C0(void *, u16);
extern void fn_80027AD4(void *, u32, int, void *, void *, u32);
extern void fn_800D12C0(void *, int, void *, int, int);

void fn_13_5400(u8 *arg0) {
    u8 sp_frame[0x70] __attribute__((aligned(16)));
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp20 (*(u32 * *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(u32 * *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp38 (*(s32 *)(sp_frame + 0x28))
#define arg_sp3C (*(u16 *)(sp_frame + 0x2C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x30))
#define arg_sp44 (*(s32 *)(sp_frame + 0x34))
#define arg_sp48 (*(s32 *)(sp_frame + 0x38))
#define arg_sp4C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x40))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x60))

    u8 *p;
    u8 *r30;
    u8 *r31;
    s32 r29;
    u32 tmp;
    u8 matched;
    f32 f;
    f32 fl;

    p = *(u8 **) (arg0 + 0xC0);
    if (p != 0 && *(u32 *) p == *(u32 *) (arg0 + 0xC4)) {
        /* p kept */
    } else {
        p = 0;
    }
    if (p == 0 || *(s8 *) (p + 0x222) != 0) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    r30 = arg0;
    r31 = lbl_13_rodata_554;
    r29 = 0;
    do {
        matched = 0;
        tmp = *(u32 *) (r30 + 0xD0);
        if (tmp != 0 && *(u32 *) tmp == *(u32 *) (r30 + 0xD4)) {
            matched = 1;
        }
        if (matched == 0) {
            *(f32 *) (r30 + 0xD8) = *(f32 *) (r30 + 0xD8) - lbl_80385B08;
            if (*(f32 *) (r30 + 0xD8) <= lbl_13_rodata_6A0) {
                fn_800D335C(&arg_sp30, r30 + 0xD0, p, 0x261, r31, 0, 0, 1, lbl_13_rodata_6C0);
                arg_sp28 = *(u32 * *) (r30 + 0xD0);
                arg_sp2C = *(s32 *) (r30 + 0xD4);
                fn_800D2EF8(&arg_sp28, p + 0x40);
                arg_sp20 = *(u32 * *) (r30 + 0xD0);
                arg_sp24 = *(s32 *) (r30 + 0xD4);
                fl = lbl_13_rodata_6C8 * (f32) r29 + *(f32 *) (arg0 + 0xCC);
                fl = lbl_13_rodata_6C4 + fl;
                fl = lbl_13_rodata_6CC / fl;
                fn_800D23DC(&arg_sp20, fl);
            }
        }
        r29 += 1;
        r31 += 0xC;
        r30 += 0xC;
    } while (r29 < 2);
    *(f32 *) (arg0 + 0xCC) = *(f32 *) (arg0 + 0xCC) - lbl_80385B08;
    if (*(f32 *) (arg0 + 0xCC) <= lbl_13_rodata_6A0) {
        fn_8015D214(arg0 + 0x40);
        fn_8015EAE8(&arg_sp70, lbl_80223480);
        fn_8015EA1C(&arg_sp60, lbl_13_rodata_554 + *(s16 *) (arg0 + 0xC8) * 0xC);
        r30 = *(u8 **) (arg0 + 0x10);
        r31 = fn_8003D1D4(lbl_802B2900, *(u32 *) (lbl_802A2B60 + 0x190), -1, 0x400);
        if (r31 != 0) {
            fn_8002010C(r31, 4, 0xC1);
            fn_8001F4C0(r31, (u16) * (s16 *) (lbl_13_data_148 + 6));
            *(u32 *) (r31 + 0x2C) = (u32) &fn_13_887C;
            *(u32 *) (r31 + 0x20) = (u32) &fn_13_88E8;
            *(s16 *) (r31 + 0xE4) = 0;
            *(s32 *) (r31 + 0xA8) = 0x1635;
            *(s16 *) (r31 + 0xF6) = 0x7D;
            *(s8 *) (r31 + 0xAC) = 2;
            *(f32 *) (r31 + 0x100) = *(f32 *) (lbl_13_bss_460 + 0);
            *(f32 *) (r31 + 0x104) = *(f32 *) (lbl_13_bss_460 + 4);
            *(f32 *) (r31 + 0x108) = *(f32 *) (lbl_13_bss_460 + 8);
            *(f32 *) (r31 + 0x1A8) = lbl_13_rodata_6A0;
            fn_80027AD4(r31 + 0x120, (u32) r30, 5, &arg_sp60, &arg_sp70, (u32) * (s16 *) (r31 + 0xF6));
            *(f32 *) (r31 + 0x1A4) = *(f32 *) (lbl_802A3050 + (s16) * (s16 *) (r31 + 0xF6) * 0x28 + 8);
            *(u16 *) (r31 + 0xC8) = (u16) (*(u16 *) (r31 + 0xC8) | 0xC000);
            fn_800D12C0(r31, 0x7D, r31 + 0x40, 0, 1);
        }
        if (r31 != 0) {
            arg_sp40 = 0;
            arg_sp44 = -1;
            arg_sp48 = *(s32 *) (lbl_13_rodata_56C + 0);
            arg_sp4C = *(s32 *) (lbl_13_rodata_56C + 4);
            arg_sp50 = *(s32 *) (lbl_13_rodata_56C + 8);
            arg_sp38 = *(s32 *) (lbl_13_rodata_578 + 0);
            arg_sp3C = *(u16 *) (lbl_13_rodata_578 + 4);
            fn_800D335C(&arg_sp18, &arg_sp40, r31, 0x262, &arg_sp48, &arg_sp38, 0, 1, lbl_13_rodata_6D0);
            arg_sp10 = arg_sp40;
            arg_sp14 = arg_sp44;
            fn_800D2EF8(&arg_sp10, r31 + 0x40);
        }
        *(f32 *) (arg0 + 0xCC) = lbl_13_rodata_6C8;
        *(s16 *) (arg0 + 0xC8) = (s16) (*(s16 *) (arg0 + 0xC8) + 1);
        if (*(s16 *) (arg0 + 0xC8) >= 2) {
            fn_8003CFD0(lbl_802B2900, arg0);
        }
    }
}
