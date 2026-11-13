#include "types.h"

extern u8 lbl_802A2B60[];
extern const f32 lbl_80389F90;
extern const f32 lbl_80389F94;
extern const f32 lbl_80389F98;
extern const f32 lbl_80389F9C;
extern const f32 lbl_80389FA0;

void fn_801076BC(f32 *arg0)
{
    u8 *b = lbl_802A2B60;
    f32 v[16];
    f32 *p;
    s32 i;

    switch (b[0x153]) {
    case 2:
        v[0] = lbl_80389F90; v[1] = lbl_80389F90;
        v[2] = lbl_80389F94; v[3] = lbl_80389F98;
        v[4] = lbl_80389F94; v[5] = lbl_80389F90;
        v[6] = lbl_80389F94; v[7] = lbl_80389F98;
        break;
    case 3:
        v[0] = lbl_80389F90;  v[1] = lbl_80389F90;
        v[2] = lbl_80389F94;  v[3] = lbl_80389F9C;
        v[4] = lbl_80389F94;  v[5] = lbl_80389F90;
        v[6] = lbl_80389F94;  v[7] = lbl_80389F9C;
        v[8] = lbl_80389FA0;  v[9] = lbl_80389F9C;
        v[10] = lbl_80389F94; v[11] = lbl_80389F9C;
        break;
    default:
        v[0] = lbl_80389F90;  v[1] = lbl_80389F90;
        v[2] = lbl_80389F94;  v[3] = lbl_80389F9C;
        v[4] = lbl_80389F94;  v[5] = lbl_80389F90;
        v[6] = lbl_80389F94;  v[7] = lbl_80389F9C;
        v[8] = lbl_80389F90;  v[9] = lbl_80389F9C;
        v[10] = lbl_80389F94; v[11] = lbl_80389F9C;
        v[12] = lbl_80389F94; v[13] = lbl_80389F9C;
        v[14] = lbl_80389F94; v[15] = lbl_80389F9C;
        break;
    }
    p = v;
    for (i = 0; i < 4; i++) {
        if (b[0x152] & (1 << i)) {
            arg0[i * 4 + 0x0E] = (f32)p[0];
            arg0[i * 4 + 0x0F] = (f32)p[1];
            arg0[i * 4 + 0x10] = (f32)p[2];
            arg0[i * 4 + 0x11] = (f32)p[3];
            p += 4;
        }
    }
}
