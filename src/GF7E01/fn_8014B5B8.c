#include "types.h"

typedef struct {
    u32 n0;
    u32 n1;
    u32 n2;
    u32 i0;
    u32 i1;
    u32 i2;
    s32 k18;
    s32 k1c;
    s32 k20;
    s32 k24;
    s32 k28;
    s32 k2c;
    u8 *p30;
    u8 *p34;
    u8 *p38;
} State;

void fn_8014B5B8(s32 **arg0, State *arg1) {
    s32 *d0 = (s32 *) (arg1->p30 + arg1->i0 * 0x280);
    s32 *d1 = (s32 *) (arg1->p34 + arg1->i1 * 0x280);
    s32 *d2 = (s32 *) (arg1->p38 + arg1->i2 * 0x280);
    s32 *s0 = arg0[0];
    s32 *s1 = arg0[1];
    s32 *s2 = arg0[2];
    s32 v0;
    s32 v1;
    s32 v2;
    u32 i;

    for (i = 0; i < 0x50; i++) {
        v0 = d0[0];
        v1 = d1[0];
        v2 = d2[0];
        d0[0] = s0[0] + ((v0 * arg1->k18) >> 7);
        d1[0] = s1[0] + ((v1 * arg1->k1c) >> 7);
        d2[0] = s2[0] + ((v2 * arg1->k20) >> 7);
        s0[0] = (v0 * arg1->k24) >> 7;
        s1[0] = (v1 * arg1->k28) >> 7;
        s2[0] = (v2 * arg1->k2c) >> 7;
        v0 = d0[1];
        v1 = d1[1];
        v2 = d2[1];
        d0[1] = s0[1] + ((v0 * arg1->k18) >> 7);
        d1[1] = s1[1] + ((v1 * arg1->k1c) >> 7);
        d2[1] = s2[1] + ((v2 * arg1->k20) >> 7);
        s0[1] = (v0 * arg1->k24) >> 7;
        s1[1] = (v1 * arg1->k28) >> 7;
        s2[1] = (v2 * arg1->k2c) >> 7;
        d0 += 2;
        d1 += 2;
        d2 += 2;
        s0 += 2;
        s1 += 2;
        s2 += 2;
    }
    arg1->i0 = (arg1->i0 + 1) % arg1->n0;
    arg1->i1 = (arg1->i1 + 1) % arg1->n1;
    arg1->i2 = (arg1->i2 + 1) % arg1->n2;
}
