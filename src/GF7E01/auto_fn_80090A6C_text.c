#include "types.h"

extern const f32 lbl_80385F24;
extern const f32 lbl_80385F28;
extern const f32 lbl_80385B00;
extern const f32 lbl_803885C8;
extern const f32 lbl_803885F0;
extern const f32 lbl_80388614;
extern s32 lbl_80385F30;
extern s16 lbl_803853E0;
extern u8 lbl_802C07B0[];

extern void fn_8018A940(void *);
extern s32 fn_8018AF44(void *);
extern void fn_8018A4E4(s32);
extern s32 fn_8018A740(void);
extern void fn_8018AFDC(u16, u16, s16, s16, s32, void *, f32);
extern void fn_80189FBC(u32, u32, f32);
extern void fn_8003FC38(void);

typedef struct Ent Ent;

struct Ent {
    u8 pad0[0x24];
    s16 state;
    s8 unk26;
    s8 unk27;
    s8 unk28;
    s8 unk29;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    u8 pad36[0x1A];
    f32 unk50;
    u8 pad54[0x18];
    void *unk6C;
    s32 unk70;
};

typedef struct Arg Arg;

struct Arg {
    u8 pad0[0x38];
    s16 unk38;
    f32 unk3C;
};

void fn_80090A6C(Arg *arg0) {
    s32 i;
    Ent *p;
    s32 j;

    p = (Ent *) lbl_802C07B0;
    for (i = 0; i < 0x80; i++, p++) {
        if (p->state != 0 && p->unk6C != NULL) {
            s32 id = *((s32 *) p->unk6C);
            if (id == 0xFFFFFFFF || p->unk70 != id) {
                if (p->state == 2) {
                    fn_8018A940(p);
                }
                p->state = 0;
                p->unk6C = NULL;
            }
        }
        if (p->state == 2) {
            if (fn_8018AF44(p)) {
                if (p->unk28 < 2) {
                    p->state = 0;
                } else {
                    p->state = 4;
                }
            }
        } else if (p->state == 3) {
            if (fn_8018AF44(p)) {
                p->state = 0;
            }
        }
    }
    if (lbl_80385F28 >= lbl_80388614) {
        fn_8018A4E4(1);
    } else {
        fn_8018A4E4(0);
    }
    for (j = 0; j < 4; j++) {
        p = (Ent *) lbl_802C07B0 + lbl_80385F30;
        if (p->state == 4) {
            s16 v;
            s16 r5;
            s8 kind;
            u16 a;
            u16 b;
            f32 f;

            v = fn_8018A740();
            if (v == 0) {
                r5 = 0;
            } else {
                r5 = p->unk34;
            }
            kind = p->unk29;
            a = p->unk2C;
            b = p->unk2E;
            f = p->unk50 * (kind != 0 ? lbl_803885C8 : lbl_80385F24);
            fn_8018AFDC(a, b, (s16) r5, p->unk32, 0x3E8, p, f);
            p->state = 2;
            if (fn_8018AF44(p)) {
                p->state = 4;
            }
        }
        if (++lbl_80385F30 >= 0x80) {
            lbl_80385F30 = 0;
        }
    }
    arg0->unk38 = 0;
    arg0->unk3C = (lbl_803885C8 - arg0->unk3C) * lbl_803885F0 * lbl_80385B00 + arg0->unk3C;
    fn_8003FC38();
    {
        s16 *ids = &lbl_803853E0;

        for (i = 0; i < 4; i++) {
            fn_80189FBC((u8) ids[i], 0x40, lbl_803885C8);
        }
    }
    fn_80189FBC(1, 0xC0, lbl_803885C8);
    fn_80189FBC(0x16, 0x40, lbl_803885C8);
    fn_80189FBC(0x17, 0x40, lbl_803885C8);
    fn_80189FBC(0x1C, 0x40, lbl_803885C8);
    fn_80189FBC(0x1D, 0x40, lbl_803885C8);
    fn_80189FBC(0x1E, 0x40, lbl_803885C8);
    fn_80189FBC(0x1F, 0x40, lbl_803885C8);
}
