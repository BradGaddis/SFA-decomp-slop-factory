#include "types.h"

extern u16 lbl_80326960[];
extern s32 lbl_80386B24;
extern void fn_8018CE8C(void *, ...);
__declspec(section ".data") extern u8 lbl_80216150;

typedef struct {
    u8 pad0[4];
    u32 idx;
} Arg;

void fn_8018D624(Arg *arg0) {
    s32 i = arg0->idx;
    lbl_80326960[i] = 3;
    lbl_80386B24 = 0;
    fn_8018CE8C(&lbl_80216150);
}
