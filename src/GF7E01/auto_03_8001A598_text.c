#include "types.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s16 f38;
    s16 f3A;
    s16 f3C;
    s32 f40;
} Ent;

extern Ent lbl_8029C640[];
extern void fn_80019D38(void);
u32 fn_8001A598(u32 arg0, Ent *arg1) {
    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x60)) {
        return -1U;
    }
    arg1->f00 = lbl_8029C640[arg0].f00;
    arg1->f04 = lbl_8029C640[arg0].f04;
    arg1->f08 = lbl_8029C640[arg0].f08;
    arg1->f0C = lbl_8029C640[arg0].f0C;
    arg1->f10 = lbl_8029C640[arg0].f10;
    arg1->f14 = lbl_8029C640[arg0].f14;
    arg1->f18 = lbl_8029C640[arg0].f18;
    arg1->f1C = lbl_8029C640[arg0].f1C;
    arg1->f20 = lbl_8029C640[arg0].f20;
    arg1->f24 = lbl_8029C640[arg0].f24;
    arg1->f28 = lbl_8029C640[arg0].f28;
    arg1->f2C = lbl_8029C640[arg0].f2C;
    arg1->f30 = lbl_8029C640[arg0].f30;
    arg1->f34 = lbl_8029C640[arg0].f34;
    arg1->f38 = lbl_8029C640[arg0].f38;
    arg1->f3A = lbl_8029C640[arg0].f3A;
    arg1->f3C = lbl_8029C640[arg0].f3C;
    arg1->f40 = lbl_8029C640[arg0].f40;
    return 0U;
}
u32 fn_8001A658(u32 arg0, u32 arg1) {
    Ent *e;
    s16 temp_r0;
    s16 temp_r3;

    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x60)) {
        return -1U;
    }
    e = &lbl_8029C640[arg0];
    temp_r0 = e->f38;
    if (temp_r0 == 2) {
        return -2U;
    }
    temp_r3 = e->f3C;
    if (temp_r3 == 2) {
        return -3U;
    }
    if ((temp_r0 == 1) || (temp_r3 == 1)) {
        e->f00 = 0;
        e->f04 = 0;
        e->f0C = 0;
        e->f08 = (s32) fn_80019D38;
        e->f10 = -1;
        e->f14 = 0;
        e->f18 = 0;
        e->f28 = 0;
        e->f2C = 0;
        e->f20 = 0;
        e->f1C = 0;
        e->f34 = 0;
        e->f30 = 0;
        e->f40 = 0;
        e->f00 = 0;
        e->f38 = 0;
        e->f3A = 0;
        e->f3C = 1;
    }
    return 0U;
}
