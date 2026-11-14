#include "types.h"

typedef struct {
    f32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} S;

__declspec(section ".data") extern M2C_UNK lbl_80305948;
__declspec(section ".data") extern S lbl_80325948[];
extern const f32 lbl_8038AFA4;
extern s32 fn_8018D670(u32);
extern u32 fn_8018D5DC(u32);
extern s32 fn_8018C08C(u32, u32, u32, u32, u32 *, u32, s8, f32);

u32 fn_8018B05C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4, u32 *arg5, f32 farg0) {
    s32 v;
    u32 t;

    v = fn_8018D670(arg0 & 0xFFFF);
    if (v < 0) {
        goto store;
    }
    if ((fn_8018D5DC((u16)v) & 0xFFFF) <= (arg1 & 0xFFFF)) {
        v = 0x80000011;
    } else {
        t = *(u32 *)((u8 *)&lbl_80305948 + (v << 10) + ((arg1 << 2) & 0x3FFFC));
        /* add `extern f32 fn_8018C08C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        v = fn_8018C08C((u16)v, arg1, arg2, arg3, arg5, 0, (s8)*(u8 *)(t + 0x2B), lbl_8038AFA4);
    }
store:
    lbl_80325948[arg5[0]].unk0 = farg0 / (f32)arg4;
    lbl_80325948[arg5[0]].unk4 = arg4;
    lbl_80325948[arg5[0]].unkC = (u32)arg5;
    lbl_80325948[arg5[0]].unk8 = 0;
    return (u32)v;
}
