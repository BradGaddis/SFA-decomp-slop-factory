#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_80230734_9C;
extern u8 lbl_80232E38_A50;
extern const f32 lbl_12_rodata_93C[];
extern const f32 lbl_12_rodata_940[];
extern const f32 lbl_12_rodata_944[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_80020288(void *, s32);
extern void fn_80123974(void *, void *, u32);
extern u32 fn_80094DE8(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void fn_12_14FCC(void *, void *);
extern void fn_12_14D24(void);
extern void fn_12_14DFC(void);
extern void fn_12_14EA4(void);
extern void fn_12_15434(void);
extern void fn_12_154A4(void);
extern void fn_12_15530(void);
extern void fn_12_156AC(void);
extern void fn_801239BC(void);

void *fn_12_14ADC(s32 arg0, u8 *arg1) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (p != 0) {
        fn_8002010C(p, 4, 0x70);
        *(u16 *) (p + 0xC8) = 0xC100;
        *(void **) (p + 0xC4) = (void *) fn_801239BC;
        if (*(u8 *) (arg1 + 0x31) & 0xF) {
            *(void **) (p + 0x20) = (void *) fn_12_14EA4;
            *(void **) (p + 0x24) = (void *) fn_12_14DFC;
            *(void **) (p + 0x2C) = (void *) fn_12_14D24;
            fn_80020288(p, 4);
            *(u16 *) (p + 0x100) = 0x9000;
            if (*(u16 *) (arg1 + 2) == 0x1E) {
                *(s32 *) (p + 0xA8) = 0x5E8;
                *(s32 *) (p + 0x30C) = 0x40;
                *(s16 *) (p + 0xE0) = 0x1388;
                *(s16 *) (p + 0xDE) = 0x1388;
            } else {
                *(s32 *) (p + 0xA8) = 0x15D9;
                *(s32 *) (p + 0x30C) = 0x41;
                *(s16 *) (p + 0xE0) = 0x1F40;
                *(s16 *) (p + 0xDE) = 0x1F40;
            }
            *(f32 *) (p + 0x80) = *(f32 *) (arg1 + 0x10);
            *(f32 *) (p + 0x84) = *(f32 *) (arg1 + 0x14);
            *(f32 *) (p + 0x88) = *(f32 *) (arg1 + 0x18);
            *(u32 *) (p + 0x90) = *(u32 *) (arg1 + 0x20);
            *(u32 *) (p + 0x94) = *(u32 *) (arg1 + 0x24);
            *(u32 *) (p + 0x98) = *(u32 *) (arg1 + 0x28);
            *(f32 *) (p + 0x1A0) = *(f32 *) (arg1 + 0x10);
            *(f32 *) (p + 0x1A4) = *(f32 *) (arg1 + 0x14);
            *(f32 *) (p + 0x1A8) = *(f32 *) (arg1 + 0x18);
            *(f32 *) (p + 0x1C4) = lbl_12_rodata_93C[0];
            *(f32 *) (p + 0x1C0) = *lbl_12_rodata_93C;
            *(f32 *) (p + 0x1C8) = *lbl_12_rodata_940;
            *(u8 *) (p + 0xAC) = 2;
            fn_80123974(p + 0x120, p + 0x90, *(u8 *) (p + 0xAC));
            *(f32 *) (p + 0x19C) = lbl_12_rodata_944[0];
            {
                u8 v = *(u8 *) (arg1 + 0x32);

                if (v != 0) {
                    *(s16 *) (p + 0xE4) = (s16) (v * 0x64);
                } else {
                    *(s16 *) (p + 0xE4) = 8;
                }
            }
        } else {
            *(u32 *) (p + 0x150) = fn_80094DE8(&lbl_80230734_9C, &lbl_80232E38_A50);
            if (*(u32 *) (p + 0x150) == 0) {
                fn_8003CFD0(lbl_802B2900, p);
                return 0;
            }
            *(void **) (p + 0x20) = (void *) fn_12_156AC;
            *(void **) (p + 0x24) = (void *) fn_12_15530;
            *(void **) (p + 0x2C) = (void *) fn_12_154A4;
            *(void **) (p + 0x28) = (void *) fn_12_15434;
            fn_80020288(p, 4);
            fn_12_14FCC(p, arg1);
        }
        *(u16 *) (p + 6) |= 1;
    }
    return p;
}
