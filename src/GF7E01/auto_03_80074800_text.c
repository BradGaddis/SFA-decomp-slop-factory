#include "types.h"
typedef struct { u8 pad0[0xC]; f32 f0C; f32 f10; f32 f14; } Layout;
extern u8 *lbl_8022B830[];
extern u8 lbl_802BD1A0[];
extern s32 lbl_80385EAC;
void fn_80074800(s32 idx) {
    u8 **pp; f32 *dst; Layout *e; s32 i;
    lbl_80385EAC = idx;
    pp = &lbl_8022B830[idx * 4];
    dst = (f32 *)lbl_802BD1A0;
    for (i = 0; i < 4; i++, pp++) {
        e = (Layout *)*pp;
        if (e != 0) {
            dst[0] = e->f0C; dst[1] = e->f10; dst[2] = e->f14;
        }
        dst += 3;
    }
}
