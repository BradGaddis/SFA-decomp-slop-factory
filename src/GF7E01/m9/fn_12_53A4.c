#include "types.h"

extern const f32 lbl_12_rodata_234;
extern const f32 lbl_12_rodata_254;
extern f32 fn_80070990(u32, void *, f32);
extern void fn_8015D214(void *);
extern void fn_80019BE0(void);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80019898(s32, s32);
extern void fn_8012427C(void *, void *);
extern void fn_801621B0(s32, f32);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);

typedef struct { unsigned char :5; unsigned char b2:1; unsigned char :2; } Flag8;

void fn_12_53A4(u8 *self) {
    u8 *owner;
    u8 *p;
    s32 i;
    f32 t;
    f32 lim;

    owner = *(u8 **) (self + 0x368);
    if (*(u16 *) (owner + 0x100) & 0x1000) {
        fn_8015D214(owner + 0x40);
        fn_80019BE0();
        fn_80019A1C(0);
        fn_80019A1C(1);
        if (lbl_12_rodata_234 == *(f32 *) (owner + 0xE8)) {
            fn_80019C50(owner + 0x190);
            fn_80019808(0, owner + 0x1B8, owner + 0x1A0);
            fn_80019898(0, 1);
        } else {
            fn_8012427C(owner + 0xE8, owner + 0x70);
        }
        p = self;
        for (i = 0; i < *(s8 *) (self + 0x378); i++, p += 0xC0) {
            t = fn_80070990(*(u32 *) (p + 0xA8), p + 0x40,
                            lbl_12_rodata_254);
            if (*(f32 *) (owner + 0x184) < t) {
                t = *(f32 *) (owner + 0x184);
            }
            if (t <= lbl_12_rodata_234) {
                ((Flag8 *) (p + 0xB1))->b2 = 0;
            } else {
                ((Flag8 *) (p + 0xB1))->b2 = 1;
                fn_8015D214(p + 0x40);
                fn_801621B0(*(u32 *) (p + 0xA8), t);
            }
        }
        fn_80124254();
        fn_800198B8();
        fn_800198B8();
        fn_80019B90();
    } else {
        {
            u8 *q = self;
            s32 j;
            for (j = 0; j < *(s8 *) (self + 0x378); j++, q += 0xC0) {
                ((Flag8 *) (q + 0xB1))->b2 = 0;
            }
        }
    }
}
