#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
} P2;

extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_160;
extern const f32 lbl_14_rodata_17C;
extern const f32 lbl_14_rodata_198;
extern const f32 lbl_14_rodata_19C;
extern const f32 lbl_14_rodata_1A0;
extern const f32 lbl_14_rodata_1A4;
extern const f32 lbl_14_rodata_1A8;
extern const f32 lbl_14_rodata_1AC;
extern const f32 lbl_14_rodata_1B0;

extern void fn_80015884(Vec *, Vec *, void *);
extern void fn_800D335C(P2 *, void *, void *, s32, Vec *, s32, s32, s32, f32);
extern void fn_800D2EF8(P2 *, void *);
extern void fn_800D2D78(P2 *, void *);

void fn_14_318C(u8 *self) {
    u8 *p;
    Vec v;
    Vec out;
    P2 a;
    P2 b;
    P2 t1;
    P2 c;
    P2 t2;
    P2 d;
    P2 t3;

    if (*(f32 *)(*(u8 **)(self + 0x10) + 0x104) > lbl_14_rodata_A8 &&
        *(s16 *)(*(u8 **)(self + 0x10) + 0xDE) > 0) {
        *(u8 *)(self + 0xCC) = 0x1E;
    } else {
        *(u8 *)(self + 0xCC) = 7;
    }
    switch (*(s32 *)(self + 0x34)) {
    case 0:
    p = *(u8 **)(self + 0x10);
    if (*(s16 *)(p + 0xDE) <= 0) {
        v.x = lbl_14_rodata_A8;
        v.y = lbl_14_rodata_A8;
        v.z = lbl_14_rodata_198;
        fn_80015884(&out, &v, self + 0x40);
        fn_800D335C(&a, 0, self, 0x17, &out, 0, 0, 1, lbl_14_rodata_160);
        fn_800D335C(&b, p + 0x14C, self, 7, &v, 0, 0, 1, lbl_14_rodata_19C);
        t1 = *(P2 *)(p + 0x14C);
        fn_800D2EF8(&t1, self + 0x40);
        v.y = lbl_14_rodata_17C;
        v.x = lbl_14_rodata_1A0;
        v.z = lbl_14_rodata_17C;
        fn_800D335C(&c, p + 0x154, self, 0x3A, &v, 0, 0, 1, lbl_14_rodata_1A4);
        t2 = *(P2 *)(p + 0x154);
        fn_800D2D78(&t2, self + 0x70);
        v.x = lbl_14_rodata_1A8;
        v.y = lbl_14_rodata_1AC;
        v.z = lbl_14_rodata_1B0;
        fn_800D335C(&d, p + 0x15C, self, 0x3A, &v, 0, 0, 1, lbl_14_rodata_1A4);
        t3 = *(P2 *)(p + 0x15C);
        fn_800D2D78(&t3, self + 0x70);
        *(u16 *)(self + 6) = *(u16 *)(self + 6) & 0xFFFC;
        *(s32 *)(self + 0x34) = *(s32 *)(self + 0x34) + 1;
        break;
    }
    *(f32 *)(self + 0xE8) = *(f32 *)(p + 0xE8);
        break;
    default:
        break;
    }
}
