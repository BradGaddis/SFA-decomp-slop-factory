#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z; s32 w; } Rec;

extern Vec3 lbl_802A2B50;
extern u8 lbl_802A2B60[];
extern s32 *lbl_4_bss_270;
extern s8 lbl_4_bss_274[];
extern f32 lbl_4_rodata_130;
extern s32 fn_4_3CE0(s32, Vec3 *, s32 *, s32 *);

s32 fn_4_3B60(s32 arg0, s32 arg1, Vec3 *arg2, s32 *arg3, s32 *arg4) {
    s32 idx = 0;
    *arg4 = idx;
    if (lbl_4_bss_270 == 0) {
        arg2->x = lbl_802A2B50.x;
        arg2->y = lbl_802A2B50.y;
        arg2->z = lbl_802A2B50.z;
        return -1;
    }
    if (arg1 == 0) {
        arg3[0] = idx;
        arg3[2] = idx;
        switch (lbl_802A2B60[0x14D]) {
        case 0:
            *arg4 = idx;
            break;
        case 1:
            idx = 2;
            *arg4 = 3;
            break;
        case 2:
        default:
            idx = 1;
            *arg4 = idx;
            break;
        case 3:
            idx = 1;
            *arg4 = 2;
            break;
        }
        {
            s32 count = lbl_4_bss_270[0xD + idx];
            s32 off = lbl_4_bss_270[1 + idx];
            Rec *base = (Rec *)((u8 *)lbl_4_bss_270 + off);
            if (count < arg0) {
                f32 f = lbl_4_rodata_130;
                arg2->x = f;
                arg2->y = f;
                arg2->z = f;
                arg3[1] = 0;
            } else {
                Rec *r = base + lbl_4_bss_274[arg0];
                arg2->x = r->x;
                arg2->y = r->y;
                arg2->z = r->z;
                arg3[1] = (r->w << 16) / -360;
            }
        }
        return 0;
    }
    return fn_4_3CE0(arg0, arg2, arg3, arg4);
}