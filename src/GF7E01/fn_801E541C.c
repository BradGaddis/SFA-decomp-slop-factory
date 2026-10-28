#include "types.h"

s32 fn_801D8784(u32);
void fn_801D8664(u32);
void fn_801E5904(u32);


typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad1[0x34];
    u32 f40;
    u8 pad2[0x20];
    s32 f64;
    s32 f68;
    s32 f6c;
} S;

__declspec(section ".data") extern S *lbl_80380840;

u32 fn_801E541C(u32 arg0) {
    S *self = (S *) arg0;
    s32 temp_r3;
    u32 temp_r30;

    temp_r30 = self->f40;
    self->f64 = 1;
    if (self->f4 != 1) {
        self->f64 = 0;
        return 0U;
    }
    lbl_80380840 = self;
    self->f68 = 1;
    fn_801D8664(temp_r30);
    self->f68 = 0;
    if (self->f8 == 0) {
        self->f6c = 0;
    } else {
        self->f6c = 1;
        fn_801E5904((u32) self);
    }
    self->f64 = 0;
    temp_r3 = fn_801D8784(temp_r30);
    return (u32) ((1 - temp_r3) | (temp_r3 - 1)) >> 0x1FU;
}
