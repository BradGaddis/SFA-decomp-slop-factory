#include "types.h"

extern s32 fn_4_3CE0();
extern u32 lbl_4_bss_270;
extern u8 lbl_4_bss_274[];
extern const f32 lbl_4_rodata_130;
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];

typedef struct { f32 x; f32 y; f32 z; s32 rot; } Unk16;

s32 fn_4_3B60(s32 arg0, s32 arg1, f32 *arg2, s32 *arg3, s32 *arg4)
{
    u8 *base; u8 *base2; s32 *tbl; Unk16 *e; s32 k; s32 idx; s32 v; s32 x;
    *arg4 = 0;
    if (lbl_4_bss_270 == 0) {
        arg2[0] = *(f32 *) (lbl_802A2B50 + 0);
        arg2[1] = *(f32 *) (lbl_802A2B50 + 4);
        arg2[2] = *(f32 *) (lbl_802A2B50 + 8);
        return -1;
    }
    if (arg1 == 0) {
        arg3[0] = 0;
        arg3[2] = 0;
        x = lbl_802A2B60[0x14D];
        idx = 0;
        switch (x) {
        case 0: break;
        case 1: *arg4 = 3; idx = 2; break;
        default: idx = 1; *arg4 = idx; break;
        case 3: *arg4 = 2; idx = 1; break;
        }
        base = (u8 *) lbl_4_bss_270;
        tbl = (s32 *) (base + idx * 4);
        base2 = base + tbl[1];
        if (tbl[13] < arg0) {
            arg2[0] = lbl_4_rodata_130;
            arg2[1] = lbl_4_rodata_130;
            arg2[2] = lbl_4_rodata_130;
            arg3[1] = 0;
        } else {
            k = (s8) lbl_4_bss_274[arg0];
            e = (Unk16 *) base2;
            arg2[0] = e[k].x;
            arg2[1] = e[k].y;
            arg2[2] = e[k].z;
            v = e[k].rot << 16;
            arg3[1] = v / -360;
        }
        return 0;
    }
    return fn_4_3CE0(arg0, arg2, arg3, arg4);
}
