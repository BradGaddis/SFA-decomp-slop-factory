#include "types.h"

typedef struct {
    u8 pad0[0x34];
    s32 f_34;
    u8 pad1[0x40 - 0x38];
    f32 f_40;
    u8 pad2[0x80 - 0x44];
    f32 f_80[10];
    u32 f_A8;
    u8 pad4[0xB1 - 0xAC];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad6[0xC0 - 0xB2];
} Item;

typedef struct {
    u8 pad0[0xC0];
    Item *arr;
    s8 f_C4;
    u8 pad1[0x110 - 0xC5];
    u8 f_110[0x10];
    u8 f_120[0x18];
    u8 f_138[8];
} Obj;

f32 fn_80070990(u32, void *, f32);
void fn_8015D214(void *);
void fn_80019BE0(void);
void fn_80019A1C(s32);
void fn_80019C50(void *);
void fn_80019808(s32, void *, void *);
void fn_80019898(s32, s32);
void fn_801621B0(u32, f32);
void fn_800198B8(void);
void fn_80019B90(void);

extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6DC;

void fn_8011D9D0(Obj *o) {
    f32 thr = lbl_8038A6D8;
    Item *p = o->arr;
    s32 i;

    for (i = 0; i < o->f_C4; i++, p++) {
        f32 v = fn_80070990(p->f_A8, &p->f_40, lbl_8038A6DC);
        if (v > thr) {
            fn_8015D214(&p->f_40);
            fn_80019BE0();
            fn_80019A1C(0);
            fn_80019C50(&o->f_110);
            fn_80019808(0, &o->f_138, &o->f_120);
            fn_80019898(0, 1);
            fn_801621B0(p->f_A8, v);
            p->b5 = 1;
            fn_800198B8();
            fn_80019B90();
        } else {
            p->b5 = 0;
        }
    }
}
