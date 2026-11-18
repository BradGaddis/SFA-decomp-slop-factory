#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    s8 b0;          /* 0x0 */
    u8 b1;          /* 0x1 */
    s8 b2;          /* 0x2 */
    u8 pad;         /* 0x3 */
    f32 f4;         /* 0x4 */
    u8 *p8;         /* 0x8 */
} Entry;

typedef struct {
    f32 f0;         /* 0x0 */
    f32 f4;         /* 0x4 */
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
    s32 i;
    f32 v;
    f32 zero = lbl_8038A8EC;

    if (*(u16 *)(lbl_802A2B60 + 0x148) & 1) {
        fn_80142BD8(lbl_80260448);
        for (i = 0; i < 4; i++) {
            fn_80181630(i & 3, 0, lbl_8038A8E8);
            lbl_802DD4C0[i].b0 = 0;
            lbl_802DD4C0[i].b1 = 0;
            lbl_802DD4C0[i].f4 = zero;
            lbl_802DD4C0[i].p8 = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        Entry *e = &lbl_802DD4C0[i];
        Node *n;

        v = zero;
        if (e->p8 == 0) {
            goto out;
        }
        if (e->b2 == 0) {
            goto out;
        }
        if (e->b0 == 1) {
            e->b0 = 2;
        }
        if (e->b0 == 2) {
            if (zero == e->f4) {
                n = (Node *)e->p8;
                if (n->f4 <= zero) {
                    v = n->f4;
                    e->b0 = 0;
                    e->b1 = 0;
                    e->f4 = zero;
                    e->p8 = 0;
                } else {
                    v = n->f0;
                    e->f4 = n->f4;
                }
            } else {
                e->f4 = e->f4 - lbl_80385B08;
                if (e->f4 <= zero) {
                    e->p8 += 8;
                    e->f4 = zero;
                    v = *(f32 *)e->p8;
                } else {
                    v = *(f32 *)e->p8;
                }
            }
        }
    out:
        fn_80181630(i & 3, 0, v);
    }
}
