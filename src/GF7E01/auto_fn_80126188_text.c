#include "types.h"

typedef struct {
    s8 b0;
    u8 b1;
    s8 b2;
    u8 pad;
    f32 f4;
    u8 *p8;
} Entry;

typedef struct {
    f32 f0;
    f32 f4;
} Node;

extern u8 lbl_802A2B60[];
extern u8 lbl_80260448[];
extern f32 lbl_8038A8E8;
extern f32 lbl_8038A8EC;
extern f32 lbl_80385B08;
extern Entry lbl_802DD4C0[4];
extern void fn_80142BD8(void *p);
extern void fn_80181630(s32 ch, s32 b, f32 v);

void fn_80126188(void)
{
    volatile f32 vslot;
    f32 zero;
    Entry *e;
    s32 i;

    if (*(u16 *)(lbl_802A2B60 + 0x148) & 1) {
        s32 z0, z1, z2;
        fn_80142BD8(lbl_80260448);
        i = 0;
        zero = lbl_8038A8EC;
        e = lbl_802DD4C0;
        z0 = i;
        z1 = i;
        z2 = i;
        while (i < 4) {
            fn_80181630(i & 3, 0, lbl_8038A8E8);
            e->b0 = (s8)z0;
            e->b1 = (u8)z1;
            e->f4 = zero;
            e->p8 = (u8 *)z2;
            i++;
            e++;
        }
    }

    i = 0;
    e = lbl_802DD4C0;
    while (i < 4) {
        f32 z;
        z = lbl_8038A8EC;
        vslot = z;
        if (e->p8 == 0) goto out;
        if ((s8)e->b2 == 0) goto out;
        if ((s8)e->b0 == 1) {
            e->b0 = 2;
        }
        if ((s8)e->b0 == 2) {
            if (z == e->f4) {
                Node *n = (Node *)e->p8;
                if (n->f4 <= z) {
                    vslot = n->f4;
                    e->b0 = 0;
                    e->b1 = 0;
                    e->f4 = z;
                    e->p8 = 0;
                } else {
                    vslot = n->f0;
                    e->f4 = n->f4;
                }
            } else {
                e->f4 = e->f4 - lbl_80385B08;
                if (e->f4 <= z) {
                    e->p8 += 8;
                    e->f4 = z;
                    vslot = *(f32 *)e->p8;
                } else {
                    vslot = *(f32 *)e->p8;
                }
            }
        }
    out:
        fn_80181630(i & 3, 0, vslot);
        i++;
        e++;
    }
}
