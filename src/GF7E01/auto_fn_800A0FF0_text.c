#include "types.h"

extern u32 lbl_80386008;
extern const f32 lbl_80388B34;
extern f32 lbl_80388B38;
extern const f32 lbl_80388B48;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 f28;
    s32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u32 f40;
    s32 f44;
} Cmd;

extern void fn_8017B684(s32, u32 *, u32 *, void *);
extern u32 fn_8016F89C(Cmd *);

u32 fn_800A0FF0(s32 arg0, s32 arg1, s32 arg2, f32 f0, f32 f1, f32 f2)
{
    Cmd cmd __attribute__((aligned(16)));
    u32 b;
    u32 a;

    fn_8017B684(arg0, &a, &b, NULL);
    cmd.f00 = (f32) arg1;
    cmd.f04 = (f32) arg2;
    cmd.f08 = lbl_80388B48;
    cmd.f10 = lbl_80388B34;
    cmd.f14 = lbl_80388B34;
    cmd.f18 = (f32) a;
    cmd.f1C = (f32) b;
    cmd.f20 = f1;
    cmd.f24 = f2;
    cmd.f28 = 0;
    cmd.f2C = 0;
    cmd.f30 = lbl_80388B38;
    cmd.f34 = lbl_80388B38;
    cmd.f38 = lbl_80388B38;
    cmd.f3C = f0;
    cmd.f40 = 0x01000714;
    if (lbl_80386008 != 0U) {
        cmd.f40 |= 0x20000;
    }
    cmd.f44 = arg0;
    return fn_8016F89C(&cmd);
}
