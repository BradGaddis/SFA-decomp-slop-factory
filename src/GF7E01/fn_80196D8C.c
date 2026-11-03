#include "types.h"

extern void DCInvalidateRange(u32 addr, u32 size);
extern s32 fn_80160084(u32 a, u32 b, u32 c);
extern s32 fn_80160030(u32 addr);
extern s32 fn_80196E04(s32 arg);
extern void fn_80194E68(u32 a, s32 b);

extern u32 lbl_80386B94;
extern u32 *lbl_80386B98;
extern u32 lbl_80386B9C;
extern u32 lbl_80386BA0;
extern u32 lbl_80386BA4;

void fn_80196D8C(s32 arg0, s32 arg1) {
    if (lbl_80386B98 != 0) {
        DCInvalidateRange((u32)lbl_80386B98, lbl_80386B9C);
        fn_80160084(lbl_80386BA0, (u32)lbl_80386B98 + lbl_80386BA4, lbl_80386B9C);
        fn_80160030((u32)lbl_80386B98);
        lbl_80386B98 = 0;
    }
    fn_80194E68(lbl_80386B94, fn_80196E04(arg1));
}
