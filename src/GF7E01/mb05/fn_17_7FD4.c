#include "types.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { u32 p0; s32 p1; } Pair;
typedef struct { u8 pad[0x1FE]; u8 f1FE; } Cnt;
typedef struct { u8 pad0[0x40]; u8 f40[0xC0]; void *p100; u8 pad104[0x8]; s32 f10C; } Obj;

extern const f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_CC;
extern const f32 lbl_17_rodata_D0;
extern const f32 lbl_17_rodata_F4;
extern const f32 lbl_17_rodata_13C;
extern Vec lbl_17_rodata_A0;
extern u8 lbl_802B2900[];

extern void fn_800D335C(u8 *, Pair *, void *, u32, Vec *, u32, u32, u32, f32);
extern void fn_800D2EF8(Pair *, void *);
extern void fn_800D2718(Pair *, f32);
extern void fn_800D32DC(Pair *, u32, f32, f32);
extern void fn_800D23DC(Pair *, f32);
extern void *fn_8003D1D4(void *, void *, s32, u32);
extern void fn_17_81F4();

void fn_17_7FD4(Obj *arg0) {
    s32 i;
    Vec v;
    Pair d;
    Pair c;
    Pair b;
    Pair a;
    u8 tmp[0x8];
    Pair p;
    f32 f26;

    if (((Cnt *) arg0->p100)->f1FE != 0) {
        for (i = 0; i < (s32) ((Cnt *) arg0->p100)->f1FE; i++) {
            v = lbl_17_rodata_A0;
            p.p0 = 0;
            p.p1 = -1;
            fn_800D335C(tmp, &p, arg0, 0xE4, &v, 0, 0, 1, lbl_17_rodata_13C);
            a = p;
            fn_800D2EF8(&a, arg0->f40);
            f26 = lbl_17_rodata_D0 * (f32) i;
            b = p;
            fn_800D2718(&b, f26 * lbl_17_rodata_CC);
            c = p;
            fn_800D32DC(&c, 0, lbl_17_rodata_CC * (f26 + lbl_17_rodata_C8), lbl_17_rodata_CC * (lbl_17_rodata_F4 + (f26 + lbl_17_rodata_C8)));
            d = p;
            fn_800D23DC(&d, lbl_17_rodata_CC);
            if (arg0->f10C == 0) {
                u8 *r = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x120);
                if (r != NULL) {
                    *(f32 *) (r + 0x110) = f26;
                    *(void **) (r + 0x20) = (void *) fn_17_81F4;
                }
            }
        }
    }
}
