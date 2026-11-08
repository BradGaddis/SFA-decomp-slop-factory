#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_39C[];
extern const f32 lbl_12_rodata_3B4[];
extern const f32 lbl_12_rodata_464[];
extern const f32 lbl_12_rodata_468[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8003CFD0(void *, void *);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_80123238(void *, void *);
extern void fn_80123B4C(void *, void *, void *, f32);
extern void fn_80123034(void);
extern void fn_801239BC(void);
extern void fn_12_8CC4(void);
extern void fn_12_9290(void);

u8 *fn_12_8B18(s32 arg0, u8 *arg1) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x200);

    if (p != 0) {
        u8 buf[0x38];

        fn_8002010C(p, 4, 0x71);
        *(u16 *) (p + 0xC8) = 0xC100;
        *(void **) (p + 0xC4) = (void *) fn_801239BC;
        *(void **) (p + 0x20) = (void *) fn_12_8CC4;
        *(void **) (p + 0x2C) = (void *) fn_80123034;
        if (fn_80123238(p, arg1) != 0) {
            u8 v;
            f32 n;

            *(u32 *) (p + 0xA8) = 0x5BB;
            fn_8001F4C0(p, 0x12C);
            v = *(u8 *) (arg1 + 0x32);
            *(s16 *) (p + 0xE4) = v ? v : 1;
            if (*(u8 *) (arg1 + 0x33) != 0) {
                n = lbl_12_rodata_39C[0] * (f32) * (u8 *) (arg1 + 0x33);
            } else {
                n = lbl_12_rodata_464[0];
            }
            *(f32 *) (p + 0x1F0) = n;
            {
                s32 b = (0xF - (*(u8 *) (arg1 + 0x31) & 0xF)) == 0;
                *(s8 *) (p + 0x1FE) = (s8) b;
            }
            *(s16 *) (p + 0x1C4) = 0x3A;
            *(f32 *) (p + 0x1CC) = lbl_12_rodata_468[0];
            *(f32 *) (p + 0x1D0) = lbl_12_rodata_3B4[0];
            *(u8 *) (p + 0x1C6) = 4;
            *(u8 *) (p + 0x1C7) = 4;
            *(void **) (p + 0x1D8) = (void *) fn_12_9290;
            fn_80123B4C(p, p + 0x80, buf, *(f32 *) (p + 0x84));
            if (*(s16 *) buf >= 0) {
                *(f32 *) (p + 0x84) = *(f32 *) (buf + 0x18);
            }
        } else {
            fn_8003CFD0(lbl_802B2900, p);
        }
    }
    return p;
}
