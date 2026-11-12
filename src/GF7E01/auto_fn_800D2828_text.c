#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 f[12];
} Frame;

extern u8 lbl_802D270C[];
extern void fn_800D6254(u8 *, Frame *);

void fn_800D2828(u8 *arg0, Vec4 *arg1) {
    Frame out;
    Frame tmp;
    u8 *p;
    u8 *self;
    u8 ok;

    self = M2C_FIELD(arg0, u8 **, 0);
    ok = FALSE;
    if (self != NULL && M2C_FIELD(self, u32 *, 0) == M2C_FIELD(arg0, u32 *, 4)) {
        ok = TRUE;
    }
    if ((u8) ok == 0) {
        return;
    }
    if (arg1 != NULL) {
        tmp.f[0] = arg1[0].x;
        tmp.f[1] = arg1[0].y;
        tmp.f[2] = arg1[0].z;
        tmp.f[3] = arg1[1].x;
        tmp.f[4] = arg1[1].y;
        tmp.f[5] = arg1[1].z;
        tmp.f[6] = arg1[2].x;
        tmp.f[7] = arg1[2].y;
        tmp.f[8] = arg1[2].z;
        tmp.f[9] = arg1[3].x;
        tmp.f[10] = arg1[3].y;
        tmp.f[11] = arg1[3].z;
        p = (u8 *) &tmp;
    } else {
        p = lbl_802D270C;
    }
    out = *(Frame *) p;
    ok = FALSE;
    if (self != NULL && M2C_FIELD(self, u32 *, 0) == M2C_FIELD(arg0, u32 *, 4)) {
        ok = TRUE;
    }
    fn_800D6254(ok ? self : NULL, &out);
}
