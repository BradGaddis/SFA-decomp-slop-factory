#include "types.h"

extern void fn_801D8F1C(u32);
extern s32 fn_801CDF30(u32);
extern s32 fn_801DF5FC(s32, s32, s32);

typedef struct {
    s32 f0;
    u8 pad[0x70];
} Rec74;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad1[0x20];
} Rec44;

void fn_801D919C(u32 arg0) {
    u8 *base = (u8 *) arg0;
    s32 *q;
    s32 *t;
    s32 r4;
    s32 r5;
    s32 v;
    s32 r0;
    s32 i;
    s32 j;

    if (*(u32 **) (base + 0x34C8) == NULL) {
        return;
    }
    fn_801D8F1C(arg0);
    q = *(s32 **) (base + 0x34C8);
    t = (s32 *) (base + 0x34CC);
    if (fn_801CDF30(arg0) != 0) {
        return;
    }
    r5 = 0;
    if (q[0xDAC / 4] <= 0) {
        if (t[1] == -3) {
            r4 = r5;
        } else {
            r4 = q[0xDD4 / 4];
        }
        if (r4 >= 0) {
            i = *(s32 *) (base + 0x1F3C);
            j = ((Rec74 *) (base + 0x1358))[i].f0;
            v = ((Rec44 *) (base + 0x1F28))[j].f20;
            r0 = (v < 0) ? -1 : v;
            if (r0 != -1) {
                r5 = 1;
                q[0xDAC / 4] = r4 + r0;
            }
        }
    }
    if (q[0xDB0 / 4] <= 0) {
        r0 = *(s32 *) (base + 0xDE0);
        if (r0 > 0) {
            q[0xDB0 / 4] = r0;
            r5 = 1;
            q[0xDB4 / 4] = *(s32 *) (base + 0xDE4);
        }
    }
    if (r5 == 0) {
        return;
    }
    q = *(s32 **) (base + 0x34C8);
    r0 = q[0xDD0 / 4];
    if (r0 > 0) {
        q[0xDA8 / 4] = r0;
        return;
    }
    v = q[0xDC4 / 4];
    r5 = q[0xDC8 / 4];
    r4 = q[0xDCC / 4];
    if (v > 0) {
        if (r5 > 0) {
            q[0xDA8 / 4] = fn_801DF5FC(v, r4, r5);
            return;
        }
    }
    r0 = q[4 / 4];
    if (r0 > 0) {
        q[0xDA8 / 4] = r0;
        return;
    }
    if (v <= 0) {
        v = q[0xDAC / 4];
    }
    if (r5 <= 0) {
        r5 = q[0xDB0 / 4];
        r4 = q[0xDB4 / 4];
    }
    if (v > 0) {
        if (r5 > 0) {
            q[0xDA8 / 4] = fn_801DF5FC(v, r4, r5);
            return;
        }
    }
    q[0xDA8 / 4] = q[4 / 4];
}
