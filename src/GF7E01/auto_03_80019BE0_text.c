#include "types.h"
typedef struct { f32 x, y, z; } Vec;
extern s32 lbl_80385C3C;
extern Vec lbl_802FBAE0;
extern Vec lbl_8029C5E0[];
void fn_80019BE0(void) {
    s32 i;
    if (lbl_80385C3C >= 8) return;
    i = lbl_80385C3C;
    lbl_80385C3C = i + 1;
    lbl_8029C5E0[i].x = lbl_802FBAE0.x;
    lbl_8029C5E0[i].y = lbl_802FBAE0.y;
    lbl_8029C5E0[i].z = lbl_802FBAE0.z;
}
