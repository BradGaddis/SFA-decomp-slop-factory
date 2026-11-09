#include "types.h"

typedef struct {
    u8 pad0[0x348];
    u32 *p348;
    u32 f34C;
    u32 *p350;
    u32 f354;
    s16 f358;
    s16 f35a;
    s16 f35c;
} Obj;

extern void fn_800D32DC(void *, s32, f32, f32);
extern s32 fn_80091020(s32, f32);
extern f32 lbl_11_rodata_1368;
extern s32 lbl_80385F88;

void fn_11_2D680(Obj *arg0) {
    u32 sp10[2];
    u32 sp8[2];
    u8 flag;
    volatile Obj *vp = arg0;

    flag = 0;
    if ((arg0->p350 != NULL) && (*arg0->p350 == arg0->f354)) {
        flag = 1;
    }
    if (flag != 0) {
        sp10[0] = (u32) vp->p350;
        sp10[1] = vp->f354;
        fn_800D32DC(sp10, 0, lbl_11_rodata_1368, lbl_11_rodata_1368);
    }
    flag = 0;
    if ((arg0->p348 != NULL) && (*arg0->p348 == arg0->f34C)) {
        flag = 1;
    }
    if (flag != 0) {
        sp8[0] = (u32) vp->p350;
        sp8[1] = vp->f354;
        fn_800D32DC(sp8, 0, lbl_11_rodata_1368, lbl_11_rodata_1368);
    }
    arg0->f358 = (s16) fn_80091020(arg0->f358, lbl_11_rodata_1368);
    arg0->f35a = (s16) fn_80091020(arg0->f35a, lbl_11_rodata_1368);
    arg0->f35c = (s16) fn_80091020(arg0->f35c, lbl_11_rodata_1368);
    lbl_80385F88 = 0;
}
