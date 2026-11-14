#include "types.h"

typedef struct {
    u8 pad0;
    u8 pad1;
    u8 f2;
} Tri;

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x18];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u8 pad30[0x04];
    u32 f34;
    u8 pad38[0x2C];
    u32 f64;
    u32 f68;
    u8 pad6C[0x38];
    u8 fA4;
} Obj;

extern u8 lbl_802B2900[];
extern u8 lbl_7_bss_0[];
extern u8 lbl_7_bss_4[];
extern Tri lbl_7_data_18C[];
extern const f32 lbl_7_rodata_7C;
extern const f32 lbl_7_rodata_80;

extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_7_1AE4(void);
extern void fn_8009FA0C(void);
extern void fn_7_1808(void);
extern void fn_7_1944(void);
extern void fn_80177C48(void);
extern void fn_80177DE8(s32, s32);
extern void fn_80177E2C(s32, s32);
extern void fn_80177EC8(s32, f32, f32, f32);
extern void fn_80177EF0(s32, f32, f32, f32);
extern void fn_80177E7C(s32, f32, f32, f32);
extern void fn_80177F18(s32, s32);

void fn_7_1C0(Obj *a) {
    Obj *o;
    void *x;
    u32 i;

    o = (Obj *) fn_8003D1D4(lbl_802B2900, a, -1, 0x348);
    if (o == 0) {
        return;
    }
    o->f20 = (u32) fn_7_1AE4;
    o->f24 = (u32) fn_8009FA0C;
    o->f2C = (u32) fn_7_1944;
    o->f28 = (u32) fn_7_1808;
    o->f06 = o->f06 | 1;
    o->f34 = 0x15;

    fn_80177C48();
    fn_80177DE8(0, 1);
    fn_80177E2C(0, 1);
    fn_80177EC8(0, lbl_7_rodata_7C, lbl_7_rodata_7C, lbl_7_rodata_7C);
    fn_80177EF0(0, lbl_7_rodata_7C, lbl_7_rodata_7C, lbl_7_rodata_7C);
    fn_80177E7C(0, lbl_7_rodata_80, lbl_7_rodata_80, lbl_7_rodata_80);
    fn_80177F18(0, 0x40);

    o->fA4 = lbl_7_bss_4[0];
    *(u32 *) lbl_7_bss_0 = (u32) o;

    x = fn_8003D1D4(lbl_802B2900, 0, -1, 0x240);
    if (x != 0) {
        o->f64 = (u32) x;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    x = fn_8003D1D4(lbl_802B2900, 0, -1, 0x240);
    if (x != 0) {
        o->f68 = (u32) x;
    }

    for (i = 0; i < 0x4C; i++) {
        lbl_7_data_18C[i].f2 = 0;
    }
}
