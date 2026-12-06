#include "types.h"

typedef struct { f32 x,y,z,w; } Vec4;

extern u8 lbl_802A2B60[];
extern const f32 lbl_80389F90;
extern const f32 lbl_80389F94;
extern const f32 lbl_80389F98;
extern const f32 lbl_80389F9C;
extern const f32 lbl_80389FA0;

void fn_801076BC(u8 *arg0) {
    f32 tmp[16];
    u8 *g = lbl_802A2B60;

    switch (g[0x153]) {
    case 2: {
        f32 *p;
        s32 i;
        f32 a;
        f32 b;
        f32 c;
        b = lbl_80389F90;
        a = lbl_80389F94;
        c = lbl_80389F98;
        tmp[0] = b;
        tmp[1] = b;
        tmp[2] = a;
        tmp[3] = c;
        tmp[4] = a;
        tmp[5] = b;
        tmp[6] = a;
        tmp[7] = c;
        p = tmp;
        for (i = 0; i < 4; i++) {
            if (g[0x152] & (1 << i)) {
                f32 *d = (f32 *)(arg0 + 0x38 + i * 0x10);
                d[0] = p[0];
                d[1] = p[1];
                d[2] = p[2];
                d[3] = p[3];
                p += 4;
            }
        }
        break; }
    case 3: {
        f32 *p;
        s32 i;
        f32 a = lbl_80389F94;
        f32 b = lbl_80389F90;
        f32 c = lbl_80389F9C;
        f32 d = lbl_80389FA0;
        tmp[0] = b;
        tmp[1] = b;
        tmp[2] = a;
        tmp[3] = c;
        tmp[4] = a;
        tmp[5] = b;
        tmp[6] = a;
        tmp[7] = c;
        tmp[8] = d;
        tmp[9] = c;
        tmp[10] = a;
        tmp[11] = c;
        p = tmp;
        for (i = 0; i < 4; i++) {
            if (g[0x152] & (1 << i)) {
                f32 *d = (f32 *)(arg0 + 0x38 + i * 0x10);
                d[0] = p[0];
                d[1] = p[1];
                d[2] = p[2];
                d[3] = p[3];
                p += 4;
            }
        }
        break; }
    case 4: {
        f32 *p;
        s32 i;
        f32 a = lbl_80389F94;
        f32 b = lbl_80389F90;
        f32 c = lbl_80389F9C;
        tmp[0] = b;
        tmp[1] = b;
        tmp[2] = a;
        tmp[3] = c;
        tmp[4] = a;
        tmp[5] = b;
        tmp[6] = a;
        tmp[7] = c;
        tmp[8] = b;
        tmp[9] = c;
        tmp[10] = a;
        tmp[11] = c;
        tmp[12] = a;
        tmp[13] = c;
        tmp[14] = a;
        tmp[15] = c;
        p = tmp;
        for (i = 0; i < 4; i++) {
            if (g[0x152] & (1 << i)) {
                f32 *d = (f32 *)(arg0 + 0x38 + i * 0x10);
                d[0] = p[0];
                d[1] = p[1];
                d[2] = p[2];
                d[3] = p[3];
                p += 4;
            }
        }
        break; }
    }
}
