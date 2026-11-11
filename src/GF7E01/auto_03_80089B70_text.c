#include "types.h"

extern f32 lbl_80385B00;
extern void *lbl_80385EC0;
extern const f32 lbl_80388448;
extern f32 lbl_8038844C;
extern const f32 lbl_80388460;
extern f32 lbl_80388464;

void fn_80089B70(u32 arg0, f32 farg0, f32 farg1) {
    void *s;
    f32 a;
    f32 b;
    f32 r;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 len;
    f32 inv;

    if (lbl_80385EC0 != NULL) {
        if (arg0 != 0) {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x184) = (f32) M2C_FIELD(arg0, f32 *, 0);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x188) = (f32) M2C_FIELD(arg0, f32 *, 4);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x18C) = (f32) M2C_FIELD(arg0, f32 *, 8);
        } else {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x184) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x38);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x188) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x3C);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x18C) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x40);
        }
        if (farg0 >= lbl_80388448) {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x190) = (f32) (farg0 / lbl_80388460);
        } else {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x190) = (f32) (M2C_FIELD(lbl_80385EC0, f32 *, 0x48) / lbl_80388460);
        }
        M2C_FIELD(lbl_80385EC0, f32 *, 0x194) = farg1;
        if (farg1 <= lbl_80388448) {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x194) = (f32) lbl_80388464;
            s = lbl_80385EC0;
            b = M2C_FIELD(s, f32 *, 0x194);
            if (b > lbl_80385B00) {
                a = M2C_FIELD(s, f32 *, 0x190);
                r = M2C_FIELD(s, f32 *, 0x48);
                inv = lbl_80385B00 * __fres(b);
                sx = M2C_FIELD(s, f32 *, 0x184) * a;
                sy = M2C_FIELD(s, f32 *, 0x188) * a;
                sz = M2C_FIELD(s, f32 *, 0x18C) * a;
                dx = M2C_FIELD(s, f32 *, 0x38) * r;
                dy = M2C_FIELD(s, f32 *, 0x3C) * r;
                dz = M2C_FIELD(s, f32 *, 0x40) * r;
                nx = (sx - dx) * inv + dx;
                ny = (sy - dy) * inv + dy;
                nz = (sz - dz) * inv + dz;
                len = ny * ny + nx * nx + nz * nz;
                if (len > lbl_80388448) {
                    inv = (f32) __frsqrte(len);
                    len *= inv;
                    nx *= inv;
                    ny *= inv;
                    nz *= inv;
                } else {
                    nx = lbl_80388448;
                    nz = lbl_8038844C;
                    ny = lbl_80388448;
                }
                M2C_FIELD(s, f32 *, 0x38) = nx;
                M2C_FIELD(s, f32 *, 0x3C) = ny;
                M2C_FIELD(s, f32 *, 0x40) = nz;
                M2C_FIELD(s, f32 *, 0x48) = len;
                M2C_FIELD(s, f32 *, 0x194) = (f32) (M2C_FIELD(s, f32 *, 0x194) - lbl_80385B00);
                return;
            }
            M2C_FIELD(s, f32 *, 0x38) = (f32) M2C_FIELD(s, f32 *, 0x184);
            M2C_FIELD(s, f32 *, 0x3C) = (f32) M2C_FIELD(s, f32 *, 0x188);
            M2C_FIELD(s, f32 *, 0x40) = (f32) M2C_FIELD(s, f32 *, 0x18C);
            M2C_FIELD(s, f32 *, 0x48) = (f32) M2C_FIELD(s, f32 *, 0x190);
            M2C_FIELD(s, f32 *, 0x194) = (f32) lbl_80388448;
        }
    }
}
