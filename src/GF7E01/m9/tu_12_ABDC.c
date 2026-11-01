#include "types.h"
extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_568[];
extern const f32 lbl_12_rodata_56C[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8003CFD0(void *, void *);
extern void fn_8001F4C0(void *, s32);
extern s32 fn_80015AFC(s32);
extern u32 fn_80123238(void *, void *);
extern void fn_80123B4C(void *, void *, void *, f32);
extern void fn_80123D10(void *);
extern void fn_80123034(void);
extern void fn_801239BC(void);
extern void fn_12_AD64(u32);

u8 *fn_12_ABDC(s32 arg0, u8 *arg1) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x1F0);

    if (p != 0) {
        u8 buf[0x38];

        fn_8002010C(p, 4, 0x5E);
        *(u16 *) (p + 0xC8) = 0x100;
        *(void **) (p + 0xC4) = (void *) fn_801239BC;
        *(void **) (p + 0x20) = (void *) fn_12_AD64;
        *(void **) (p + 0x2C) = (void *) fn_80123034;
        if (fn_80123238(p, arg1) != 0) {
            u8 v;
            f32 n;

            *(u32 *) (p + 0xA8) = 0x66F;
            fn_8001F4C0(p, 0x3C);
            v = *(u8 *) (arg1 + 0x32);
            *(s16 *) (p + 0xE4) = v ? v : 1;
            if (*(u8 *) (arg1 + 0x33) != 0) {
                n = lbl_12_rodata_568[0] * (f32) * (u8 *) (arg1 + 0x33);
            } else {
                n = lbl_12_rodata_56C[0];
            }
            *(f32 *) (p + 0x180) = n;
            *(s16 *) buf = -1;
            fn_80123B4C(p, p + 0x80, buf, *(f32 *) (p + 0x84));
            if (*(s16 *) buf >= 0) {
                f32 y = *(f32 *) (buf + 0x18);

                *(f32 *) (p + 0x84) = y;
                *(f32 *) (p + 0x154) = y;
            }
            {
                u32 t = (fn_80015AFC(3) - 0x7F) << 4;
                *(s16 *) (p + 0x1DE) = (s16) t;
            }
            *(u8 *) (p + 0x1C7) = fn_80015AFC(3) & 1;
            fn_80123D10(p);
        } else {
            fn_8003CFD0(lbl_802B2900, p);
        }
    }
    return p;
}

__declspec(section ".data") extern f32 lbl_12_rodata_578;
extern f32 lbl_80385B08;

extern u32 fn_80122B14(u32);
void fn_12_AD64(u32 arg0) {
    s16 temp_r3;
    u16 temp_r3_2;

    if ((fn_80122B14(arg0) != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1)) {
        if (M2C_FIELD(arg0, u8 *, 0x1C7) & 1) {
            M2C_FIELD(arg0, s16 *, 0x1DE) *= -1;
        }
        M2C_FIELD(arg0, s16 *, 0x1DE) = (s16) ((lbl_12_rodata_578 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s16 *, 0x1DE));
        temp_r3 = M2C_FIELD(arg0, s16 *, 0x1DE);
        if (temp_r3 >= 0x1000) {
            if (M2C_FIELD(arg0, u8 *, 0x1C7) & 1) {
                M2C_FIELD(arg0, s16 *, 0x1DE) *= -1;
            }
            M2C_FIELD(arg0, u8 *, 0x1C7) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C7) + 1);
        } else if (M2C_FIELD(arg0, u8 *, 0x1C7) & 1) {
            M2C_FIELD(arg0, s16 *, 0x1DE) *= -1;
        }
    }
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_2 & 0x4000) {
        if (temp_r3_2 & 0x2000) {
            fn_80123D9C(arg0 + 0x80, M2C_FIELD(arg0, u32 *, 0xA8), 0x39U, 0x230U);
            fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 2U);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((void *) &lbl_802B2900, (void *) arg0);
    }
}
