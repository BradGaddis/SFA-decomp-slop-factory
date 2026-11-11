#include "types.h"

extern u32 fn_8018D354();
extern void fn_8018D624();
extern void DCFlushRangeNoSync();
extern void fn_80145DD8();
extern void fn_80136388();
extern void fn_8018CE8C(u8 *, u32, ...);
extern u8 lbl_80216038[];
extern u16 lbl_80326960[];
extern u8 lbl_80326A60[];
extern u32 lbl_80385A54;
extern u32 lbl_80386B18;
extern u32 lbl_80386B24;

int fn_8018CF2C(int param_1, u32 param_2, u16 *param_3)
{
    u32 t;

    if ((u32)(lbl_80385A54 + *(u32 *)(param_1 + 0xC)) > lbl_80386B18) {
        return -0x7FFFFFE1;
    }
    if (param_3 == 0) {
        return -0x80000000;
    }
    t = (u32)fn_8018D354(param_1, lbl_80385A54) >> 31;
    if (t) {
        return t;
    }
    lbl_80386B24 = 1;
    lbl_80326960[*param_3] = 2;
    DCFlushRangeNoSync(param_2, *(u32 *)(param_1 + 0xC));
    fn_80145DD8((u32)(lbl_80326A60 + *param_3 * 0x20), *param_3, 0, 1,
                param_2, lbl_80385A54, *(u32 *)(param_1 + 0xC),
                fn_8018D624);
    lbl_80385A54 = lbl_80385A54 + *(u32 *)(param_1 + 0xC);
    while (lbl_80386B24 != 0) {
        fn_80136388();
    }
    fn_8018CE8C(lbl_80216038, lbl_80385A54);
    return 0;
}
