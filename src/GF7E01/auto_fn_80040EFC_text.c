#include "types.h"

typedef struct Unk80040EFC_arg {
    u32 unk0;
    s32 unk4;
    s32 unk8;
} Unk80040EFC_arg;

extern u8 lbl_80226CD4[];
extern u32 fn_8003E14C(u32, u32, u32, s32);

u32 fn_80040EFC(u32 arg0, u32 arg1) {
    Unk80040EFC_arg sp8;

    sp8.unk0 = arg1;
    sp8.unk4 = arg1 + 0x80;
    sp8.unk8 = arg1 + 0x90;
    return fn_8003E14C(arg0, (u32) lbl_80226CD4, (u32) &sp8, 1);
}
