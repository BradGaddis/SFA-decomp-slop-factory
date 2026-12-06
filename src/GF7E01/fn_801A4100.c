#include "types.h"

typedef struct {
    u32 a;
    u32 b;
} Range;

typedef struct {
    u8 _00[0x04];
    u32 f04;
    u8 _08[0x14 - 0x08];
    void *f14;
    u8 _18[0x48 - 0x18];
    u32 f48;
    u8 _4C[0x98 - 0x4C];
    s8 f98;
    u8 _99[0xA4 - 0x99];
    u32 fA4;
} Obj;

typedef void (*VF4)(void *, s32, s32, Range *);
typedef void (*VF3)(void *, s32, void *);

extern s32 fn_8019DC9C(u32, u32, void *);
extern s32 fn_8019E1C8(u32, u32, void *);
extern void fn_801A2248(Obj *, s32);
extern void fn_801AA83C(void *, s32, void *, void *);
extern s32 fn_801981FC(u32);
extern void fn_80198DC0(u32);
extern void fn_80198DF8(u32);
extern void fn_80198260(u32);
extern s32 fn_80198EB4(u32);
extern void fn_80198E64(u32, u32);
extern void fn_801981D8(u32, s32);
extern s32 fn_801980F0(u32);
extern void fn_801981C8(u32, s32);
extern void fn_801981D0(u32, s32);

void fn_801A4100(Obj *a) {
    s16 sp0A;
    s16 sp08;
    Range sp24;
    Range sp1C;
    Range sp14;
    Range sp0C;
    u32 t30;
    void **r29;
    s32 t27;
    s32 t26;
    s32 r28;
    s32 r3v;

    t30 = a->f04;
    r29 = (void **) a->f14;
    if (a->f98 == 0) {
        return;
    }
    sp08 = 0;
    (*(VF4 *) ((u8 *) *r29 + 0x18))(r29, 1, 0x7FFFFFFF, &sp24);
    (*(VF4 *) ((u8 *) *r29 + 0x18))(r29, 1, 0x7FFFFFFF, &sp14);
    if (fn_8019DC9C(sp24.a, sp24.b, &sp0A) != 0) {
        fn_801A2248(a, 0);
        (*(VF3 *) ((u8 *) *r29 + 0x1C))(r29, 1, &sp14);
        (*(VF3 *) ((u8 *) *r29 + 0x1C))(r29, 1, &sp24);
        return;
    }
    t27 = sp0A;
    r28 = fn_8019E1C8(sp24.a + t27, sp24.b - t27, &sp0A);
    if (r28 == 0) {
        r3v = -1;
    } else {
        r3v = fn_8019E1C8(sp14.a, sp14.b, &sp08);
    }
    t26 = sp08;
    t27 = t27 + sp0A;
    if ((r28 != 0) && (r3v != 0)) {
        (*(VF3 *) ((u8 *) *r29 + 0x1C))(r29, 1, &sp14);
        (*(VF3 *) ((u8 *) *r29 + 0x1C))(r29, 1, &sp24);
        fn_801A2248(a, 0);
        return;
    }
    if (r28 == 0) {
        (*(VF3 *) ((u8 *) *r29 + 0x1C))(r29, 1, &sp14);
        fn_801AA83C(&sp24, t27, &sp24, &sp1C);
        (*(VF3 *) ((u8 *) *r29 + 0x20))(r29, 0, &sp24);
        (*(VF3 *) ((u8 *) *r29 + 0x1C))(r29, 1, &sp1C);
    } else {
        (*(VF3 *) ((u8 *) *r29 + 0x20))(r29, 0, &sp24);
        fn_801AA83C(&sp14, t26, &sp14, &sp0C);
        (*(VF3 *) ((u8 *) *r29 + 0x20))(r29, 0, &sp14);
        (*(VF3 *) ((u8 *) *r29 + 0x1C))(r29, 1, &sp0C);
    }
    a->fA4 = a->fA4 + fn_801981FC(t30);
    fn_80198DC0(t30);
    fn_80198DF8(t30);
    fn_80198260(t30);
    if (fn_80198EB4(t30) == 2) {
        fn_80198E64(t30, a->f48);
        fn_801981D8(t30, fn_801980F0(t30));
        fn_801981C8(t30, 0);
        fn_801981D0(t30, 0);
    } else {
        fn_801A2248(a, 0);
    }
}
