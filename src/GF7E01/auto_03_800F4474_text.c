#include "types.h"

extern f32 lbl_80389ACC;
extern f32 lbl_80389AD0;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
} Obj;

u32 fn_800F4474(Obj* obj) {
    return obj->unk10 >= lbl_80389ACC;
}

u32 fn_800F4490(Obj* obj) {
    return 0;
}

void fn_800F4498(Obj* obj) {
    obj->unk10 = lbl_80389AD0;
}
