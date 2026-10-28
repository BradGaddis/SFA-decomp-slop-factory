#include "types.h"
typedef struct { f32 x, y, z; } Vec;
extern const f32 lbl_8038AB70;
extern void fn_8013B2EC(const Vec *src, Vec *dst);

u32 fn_8015E904(Vec *arg0, const Vec *arg1) {
    if ((arg1->x == lbl_8038AB70) && (arg1->y == lbl_8038AB70) && (arg1->z == lbl_8038AB70)) {
        arg0->z = lbl_8038AB70;
        arg0->y = lbl_8038AB70;
        arg0->x = lbl_8038AB70;
    } else {
        fn_8013B2EC(arg1, arg0);
    }
    return (u32) arg0;
}
