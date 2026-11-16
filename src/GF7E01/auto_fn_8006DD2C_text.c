typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct {
    u8 pad[0x24];
    f32 f24, f28, f2c, f30;
} Sub;

typedef struct {
    u8 pad[0x8];
    s16 f8;
} Obj;

typedef struct {
    f32 m[16];
} Mtx;

typedef struct {
    f32 m[12];
} Mtx34;

extern s16 lbl_80385E6C;
extern s16 lbl_80385E68;
extern s16 lbl_80385E80;
extern s16 lbl_80385E7C[2];
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern f32 lbl_80385E84;
extern f32 lbl_80385DDC;
extern f32 lbl_80385E90;
extern f32 lbl_80385E94;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387DF0;
extern const f32 lbl_80387E08;
extern f32 lbl_80387E10;
extern const f32 lbl_80387EF0;
extern const f32 lbl_80387F54;
extern f32 lbl_80387F58;
extern const f32 lbl_80387F5C;
extern const f32 lbl_80387F60;
extern const f32 lbl_80387F64;
extern f32 lbl_80387F68;
extern s32 lbl_80385194;

extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern void fn_800139B8(void *, void *, s32, s32);
extern void fn_80013228(void *, void *, void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D214(void *);
extern void fn_80016D70(s32, void *, f32);
extern void fn_800A22B4(s32, f32);
extern void fn_801621B0(s16, f32);
extern void fn_80162250(s16, s16, f32, f32);
extern void fn_8001475C(void *, void *);

void fn_8006DD2C(Obj *obj, s32 unused, Sub *sub, f32 a, f32 b) {
    Mtx34 m __attribute__((aligned(16)));
    Mtx b60 __attribute__((aligned(16)));
    Mtx b20 __attribute__((aligned(16)));
    s16 ang[3] __attribute__((aligned(16)));
    s32 i;
    s32 id;

    if (lbl_80385E74 > lbl_80387DEC && lbl_80385E78 > lbl_80387DEC) {
        i = (s32) ((f32) lbl_80385E6C
                   + (lbl_80387F54 * sub->f30
                      + (lbl_80387F58 * sub->f28 + lbl_80387F5C * sub->f2c)));
        ang[0] = (s16) (lbl_80385E74 * fn_8015F068(i));
        ang[1] = 0;
        ang[2] = (s16) (lbl_80385E78 * fn_8015EFD0(i));
        fn_800139B8(&m, ang, 2, 0);
        fn_80013228(&m, sub, &m);
        m.m[9] = sub->f24;
        m.m[10] = sub->f28;
        m.m[11] = sub->f2c;
    } else {
        fn_8001475C(&m, sub);
    }
    id = lbl_80385E80;
    if ((s16) id != 0) {
        if (!(obj->f8 & 1) && a < lbl_80385DDC && lbl_80385E68 != 0) {
            fn_80011CCC(&b20, &m);
            fn_8015D214(&b20);
            fn_800A22B4(id, b);
        } else {
            fn_80016D70(id, &m, b);
        }
    } else {
        fn_80011CCC(&b60, &m);
        fn_8015D214(&b60);
    }
    if (lbl_80385194 >= 3) {
        a = lbl_80387DEC;
    } else if (lbl_80385E90 <= lbl_80387DEC) {
        a = lbl_80387DF0;
    } else {
        a = lbl_80387E08 * (lbl_80385E94 * (lbl_80387DF0 * (lbl_80385E90 - a)));
        if (a > lbl_80387DF0) {
            a = lbl_80387DF0;
        }
    }
    if (a <= lbl_80387DEC) {
        fn_801621B0(lbl_80385E7C[1], b);
    } else {
        fn_80162250(lbl_80385E7C[1], lbl_80385E7C[0],
                    a * fn_8015EFD0((s32) (lbl_80387E10
                                          * (lbl_80385E84
                                             + (lbl_80387F60 * sub->f24
                                                + lbl_80387F64 * sub->f28
                                                - lbl_80387F68 * sub->f2c))))
                    + a,
                    lbl_80387EF0 * b);
    }
}
