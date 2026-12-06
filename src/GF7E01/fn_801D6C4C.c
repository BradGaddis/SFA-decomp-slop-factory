#include "types.h"

typedef struct { u32 w[17]; } H44;
typedef struct { u32 x, y, z; } Vec;

extern void fn_801CE988(void *);
extern s32 fn_801CEA44(void *);
extern u32 fn_801CEA70(void *, u32, u32);
extern s32 fn_801CEB3C(u32, u32);
extern void fn_801CD4F8(void *);
extern void fn_801B0C68(void *, void *, u32);
extern s32 fn_801D5BF8(void *, void *, u32);
extern s32 fn_801DB1EC(void *, s32);
extern u32 fn_801D7408(void *, u32);
extern void fn_801D5B7C(void *, void *, s32);
extern s32 fn_801DB198(void *, s32, s32, void *, s32);
extern void fn_801DA35C(void *, u32);
extern void fn_801DA284(void *, u32, u32, u32);
extern void fn_801DA3F0(void *, u32);
extern void fn_801D6604(void *, s32);
extern void fn_801D9364(void *, void *);
extern void fn_801D8C00(void *, u32);
extern void fn_801D8E18(void *, u32);
extern void fn_801D8D04(void *, u32, u32);
extern void fn_801D8B90(void *, u32);
extern void fn_801D8AB4(void *, u32, u32);
extern s32 fn_801CC9E8(void *, s32);
extern void fn_801CC9F8(void *, s32, s32);
extern void (*lbl_8037EED4)(void *);

u32 fn_801D6C4C(u32 self) {
    u32 sp248;
    s32 sp244;
    u8 big[0x190];
    H44 hdr;
    u8 buf30[0x40];
    u8 info[0x1C];
    Vec pos;
    s32 mode;
    s32 r30 = 0;
    u32 f9F0;
    u32 fD38;
    u32 fFFC;
    u32 f100C;
    u32 f1010;
    u32 fD40;
    s32 fFD4;
    void *p34C8;
    u32 q0;
    u32 q1;
    u32 q2;
    u32 q3;
    s32 r14;
    u32 q4;
    u32 f13B4;
    u32 obj;
    s32 r;
    s32 t;

    hdr = *(H44 *)self;
    mode = *(s32 *)(self + 0xA24);
    if (mode != 0) {
        if (fn_801CEA44((void *)self) != 0) {
            fn_801CEB3C(0, 0xFF000134);
        } else {
            fn_801DB198((void *)self, 0, 9, info, 0);
        }
        r30 = *(s32 *)(info + 0x14);
    }
    fn_801CE988((void *)(self + 0x78));
    fn_801CD4F8((void *)self);
    sp248 = *(u32 *)(self + 0x9F4);
    f9F0 = *(u32 *)(self + 0x9F0);
    fD38 = *(u32 *)(self + 0xD38);
    fFFC = *(u32 *)(self + 0xFFC);
    f100C = *(u32 *)(self + 0x100C);
    f1010 = *(u32 *)(self + 0x1010);
    fD40 = *(u32 *)(self + 0xD40);
    fFD4 = *(s32 *)(self + 0xFD4);
    pos = *(Vec *)(self + 0x12D8);
    p34C8 = *(void **)(self + 0x34C8);
    if (p34C8 != NULL) {
        q0 = *(u32 *)((u32)p34C8 + 0xDD0);
        q1 = *(u32 *)((u32)p34C8 + 0xDC4);
        q2 = *(u32 *)((u32)p34C8 + 0xDC8);
        q3 = *(u32 *)((u32)p34C8 + 0xDCC);
        q4 = *(u32 *)((u32)p34C8 + 0xDD4);
    } else {
        q0 = 0;
        q1 = 0;
        q2 = 0;
        q3 = 0;
        q4 = 0;
    }
    f13B4 = *(u32 *)(self + 0x13B4);
    sp244 = *(s32 *)(self + 0x13B8) * 0x10;
    r14 = fn_801D5BF8((void *)self, buf30, 0x40);
    *(u32 *)(self + 0x48) = 0;
    *(u32 *)(self + 0x4C) = 0;
    r = fn_801DB1EC((void *)self, 4);
    if (r != 0) {
        return r;
    }
    fn_801B0C68(big, (void *)(self + 0xB94), 0x190);
    obj = fn_801D7408(&hdr, 0);
    if (obj == 0) {
        return fn_801CEB3C(0, 0xFF000202);
    }
    fn_801B0C68((void *)(obj + 0xA04), big, 0x190);
    fn_801B0C68((void *)(obj + 0xB94), big, 0x190);
    fn_801D5B7C((void *)obj, buf30, r14);
    if (mode != 0) {
        if (fn_801CEA44((void *)obj) != 0) {
            r = fn_801CEB3C(0, 0xFF000134);
        } else {
            r = fn_801DB198((void *)obj, 0, 9, info, 0);
        }
        if (r != 0) {
            return r;
        }
        r14 = *(s32 *)(info + 0x14);
        if (fn_801CEA44((void *)obj) != 0) {
            r = fn_801CEB3C(0, 0xFF000135);
        } else {
            r = fn_801DB198((void *)obj, 0, 0xA, (void *)r30, r14);
        }
        if (r != 0) {
            return r;
        }
        if (fn_801CEA44((void *)obj) != 0) {
            fn_801CEB3C(0, 0xFF000135);
        } else {
            t = *(s32 *)(obj + 0x1F3C);
            if (fn_801CC9E8((void *)obj, t) != 1) {
                fn_801CC9F8((void *)obj, t, 1);
                *(u32 *)(obj + 0x44) = 1;
            }
        }
    }
    if (f9F0 != 0) {
        fn_801CEA70((void *)obj, f9F0, sp248);
    }
    if (fD38 != 0) {
        fn_801DA35C((void *)obj, fD38);
    }
    if (fFFC != 0) {
        fn_801DA284((void *)obj, fFFC, f100C, f1010);
    }
    if (fD40 != 0) {
        fn_801DA3F0((void *)obj, fD40);
    }
    if (fFD4 != 0x3E8) {
        fn_801D6604((void *)obj, fFD4);
    }
    if (pos.x != 0) {
        *(Vec *)(obj + 0x12D8) = pos;
        if (lbl_8037EED4 != NULL) {
            lbl_8037EED4(&pos);
        }
    }
    if (p34C8 != NULL) {
        fn_801D9364((void *)obj, p34C8);
        fn_801D8C00((void *)obj, q0);
        fn_801D8E18((void *)obj, q1);
        fn_801D8D04((void *)obj, q2, q3);
        fn_801D8B90((void *)obj, q4);
    }
    if (f13B4 != 0) {
        fn_801D8AB4((void *)obj, f13B4, sp244);
    }
    return 0;
}
