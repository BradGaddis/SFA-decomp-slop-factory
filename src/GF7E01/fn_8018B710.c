#include "types.h"

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
} Arg2;

extern s32 fn_8018D6BC(u16, s32);
extern s32 fn_8018D5DC(s32);
extern void fn_8018C08C(s32, s32, s32, s32, Arg2 *, s32, s32, f32);
extern u8 lbl_80305948[];

s32 fn_8018B710(s32 arg0, s32 arg1, Arg2 *arg2) {
    u8 *entry;

    if ((u32) (fn_8018D6BC((u16) arg0, arg1) + 0x80000000) == 0x10U) {
        return 0x80000010;
    }
    if ((u16) fn_8018D5DC(arg0) <= (u16) arg1) {
        return 0x80000011;
    }
    entry = (u8 *) *(u32 *) (lbl_80305948 + ((arg0 << 10) & 0x3FFFC00) + ((arg1 << 2) & 0x3FFFC));
    fn_8018C08C(arg0, arg1, (s32) arg2->f14, (s32) arg2->f1C, arg2, 1, (s32) (s8) entry[0x2B], arg2->f10);
    return 0;
}
