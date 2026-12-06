#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    s32 idx;
} Ent;

typedef struct {
    u8 pad00[0x40];
    f32 f40[8];
    f32 f60;
    u8 pad64[0xC];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    u8 pad80[0x10];
    s32 n90;
    u8 pad94[0xC];
    s32 fA0;
} Obj;

typedef struct {
    u8 pad0[0x13C];
    u8 idx;
    u8 pad1[0xD];
    u16 flags;
} Glo;

extern Glo lbl_802A2B60;
extern Ent lbl_802DCB10[32];
extern f32 lbl_8025EEA0[][4];
extern char *lbl_8025EF00[];
extern s32 lbl_80385B14;

extern const f32 lbl_8038A0D8;
extern const f32 lbl_8038A0DC;
extern const f32 lbl_8038A0E0;
extern const f32 lbl_8038A0E4;
extern const f32 lbl_8038A0E8;
extern const f32 lbl_8038A0EC;
extern const f32 lbl_8038A0F0;
extern const f32 lbl_8038A0F4;
extern const f32 lbl_8038A0F8;
extern const f32 lbl_8038A0FC;
extern const f32 lbl_8038A100;
extern const f32 lbl_8038A104;
extern const f32 lbl_8038A108;
extern const f32 lbl_8038A10C;
extern const f32 lbl_8038A110;
extern const f32 lbl_8038A114;
extern const f32 lbl_8038A118;
extern const f32 lbl_8038A11C;
extern const f32 lbl_8038A120;
extern const f32 lbl_8038A124;

extern void fn_8001DA20(s32, void *);
extern void fn_800FADE0(f32 *, s32, char *, f32, f32, f32, f32, f32);
extern void fn_8015D1C4(void);
extern void fn_8015E8A8(void *, void *, Ent *);
extern void fn_8015EB54(f32 *, Ent *);
extern f32 fn_8015ECE4(void *);
extern void fn_8016F89C(f32 *);

#define BLOCK_A()                                                              \
    do {                                                                       \
        f25 = lbl_8038A0F0 + lbl_8038A0F4 * (f32)i;                            \
        fn_800FADE0(obj->f40, 0, (char *)0x10002F81, lbl_8038A0EC, f25,        \
                    lbl_8038A0DC + f26, lbl_8038A0F8, lbl_8038A0FC);           \
        p = lbl_8025EEA0[e->idx];                                              \
        obj->f70 = p[0];                                                       \
        obj->f74 = p[1];                                                       \
        obj->f78 = p[2];                                                       \
        obj->f7C = p[3];                                                       \
        fn_8016F89C(obj->f40);                                                 \
        fn_800FADE0(obj->f40, 0, lbl_8025EF00[e->idx], lbl_8038A0EC,           \
                    lbl_8038A0FC + f25, f26, lbl_8038A0F8, lbl_8038A100);      \
        fn_8016F89C(obj->f40);                                                 \
        fn_800FADE0(obj->f40, 0, (char *)0x10002F82, lbl_8038A104,             \
                    lbl_8038A108 + f25 - lbl_8038A10C, f26, lbl_8038A110,      \
                    lbl_8038A0EC);                                             \
        fn_8016F89C(obj->f40);                                                 \
    } while (0)

#define BLOCK_B()                                                              \
    do {                                                                       \
        f25 = lbl_8038A0F0 + lbl_8038A0F4 * (f32)i;                            \
        fn_800FADE0(obj->f40, 0, (char *)0x10002F81, lbl_8038A118, f25,        \
                    lbl_8038A0DC + f26, lbl_8038A0F8, lbl_8038A0FC);           \
        p = lbl_8025EEA0[e->idx];                                              \
        obj->f70 = p[0];                                                       \
        obj->f74 = p[1];                                                       \
        obj->f78 = p[2];                                                       \
        obj->f7C = p[3];                                                       \
        obj->f60 = lbl_8038A11C;                                               \
        fn_8016F89C(obj->f40);                                                 \
        fn_800FADE0(obj->f40, 6, lbl_8025EF00[e->idx], lbl_8038A118,           \
                    lbl_8038A0FC + f25, f26, lbl_8038A0F8, lbl_8038A100);      \
        fn_8016F89C(obj->f40);                                                 \
        fn_800FADE0(obj->f40, 6, (char *)0x10002F82, lbl_8038A120,             \
                    lbl_8038A108 + f25 - lbl_8038A10C, f26, lbl_8038A110,      \
                    lbl_8038A0EC);                                             \
        fn_8016F89C(obj->f40);                                                 \
    } while (0)

void fn_8010A85C(Obj *obj) {
    Vec4 v __attribute__((aligned(16)));
    Ent *e;
    f32 f25;
    f32 f26;
    f32 *p;
    s32 i;
    s32 n;

    n = lbl_80385B14;
    if (lbl_802A2B60.flags & 0x10) {
        return;
    }
    if (obj->fA0 == 0) {
        return;
    }
    if (n > 4) {
        return;
    }
    for (e = lbl_802DCB10, i = 0; i < obj->n90; e++, i++) {
        fn_8001DA20(0, &v);
        fn_8015E8A8(&v, &v, e);
        fn_8015ECE4(&v);
        fn_8015D1C4();
        fn_8015EB54(&e->x, e);
        f26 = lbl_8038A0D8 + lbl_8038A0DC * (lbl_8038A0E0 * (f32)i);
        if (e->z < lbl_8038A0E4) {
            if (e->x < lbl_8038A0E8) {
                BLOCK_A();
            } else if (e->x > lbl_8038A114) {
                BLOCK_B();
            }
        } else {
            if (e->x > lbl_8038A124) {
                BLOCK_A();
            } else {
                BLOCK_B();
            }
        }
    }
}
