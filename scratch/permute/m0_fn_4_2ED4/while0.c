#include "types.h"

extern s32 fn_4_376C();
extern u16 fn_4_37BC();
extern void fn_4_4050();
extern void fn_4_26E4();
extern void fn_4_2C7C();
extern void fn_4_2EC0();
extern void fn_8001D458();
extern void *fn_8003D1D4();
extern s32 fn_800203E4();
extern const f32 lbl_4_rodata_11C[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E40[];
extern u8 lbl_802A2E54[];
extern u8 lbl_802B2900[];

void fn_4_2ED4(s32 arg0) {
    s32 buf[4];
    s32 i;
    s32 k;
    s32 t;
    s32 n;
    s32 a;
    s32 *base;
    s32 *q;
    u8 *s;
    void *o;
    u8 v;

    buf[0] = 0;
    buf[1] = 1;
    buf[2] = 2;
    buf[3] = 3;
    base = buf;
    q = base;
    for (i = 0; i < 4; i++) {
        k = fn_800203E4(3);
        t = *q;
        *q = base[k];
        base[k] = t;
        q++;
    }
    o = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (o != NULL) {
        M2C_FIELD(o, void **, 0x28) = (void *) fn_4_2EC0;
        v = M2C_FIELD(lbl_802A2E54, u8 *, 0);
        if ((v & 1) && (M2C_FIELD(lbl_802A2E40, u8 *, 5) != 0) && (v & 0xE)) {
            a = fn_4_376C();
            M2C_FIELD(o, u16 *, 0x9E) = fn_4_37BC();
            if (M2C_FIELD(o, u16 *, 0x9E) > 0x20U) {
                M2C_FIELD(o, u16 *, 0x9E) = 0x20U;
            }
            M2C_FIELD(o, u16 *, 0x9C) = M2C_FIELD(lbl_802A2E40, u8 *, 5);
            if ((s32) M2C_FIELD(o, u16 *, 0x9C) > a) {
                M2C_FIELD(o, u16 *, 0x9C) = (u16) a;
            }
            if ((M2C_FIELD(o, u16 *, 0x9E) != 0) && (M2C_FIELD(o, u16 *, 0x9C) != 0)) {
                M2C_FIELD(o, void **, 0x20) = (void *) fn_4_2C7C;
            }
        }
        M2C_FIELD(o, f32 *, 0x98) = lbl_4_rodata_11C[0];
        M2C_FIELD(o, u16 *, 0xA0) = M2C_FIELD(o, u16 *, 0x9E);
    }
    M2C_FIELD(lbl_802A2B60, void **, 0x188) = o;
    fn_4_4050(lbl_802A2B60);
    for (i = 0; i < 4; i++) {
        n = *base;
        if (M2C_FIELD(lbl_802A2B60, u8 *, 0x152) & (1 << n)) {
            s = lbl_802A2B60 + n * 0x48;
            M2C_FIELD(s, s32 *, 0) = 0;
            do {
                M2C_FIELD(s, s32 *, 4) = (s32) lbl_802A2B60;
                break;
            } while (0);
            o = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (o != NULL) {
                M2C_FIELD(o, s32 *, 0x38) = n;
                M2C_FIELD(o, s32 *, 0x3C) = 0;
                fn_8001D458(n);
                M2C_FIELD(s, u8 *, 0x15) = M2C_FIELD(lbl_802A2E54, u8 *, 4);
                M2C_FIELD(o, void **, 0x20) = (void *) fn_4_26E4;
            }
        }
        base++;
    }
}
