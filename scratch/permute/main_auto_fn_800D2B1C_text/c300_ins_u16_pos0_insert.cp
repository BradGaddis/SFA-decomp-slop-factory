#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D63C8(void *, void *);

__declspec(section ".data") extern M2C_UNK lbl_802D270C;

extern "C" void fn_800D2B1C(u32 arg0, u32 arg1) {
    u16 s0;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u32 *temp_r5;
    u32 *var_r7;
    u32 var_r4;
    u8 var_r5;
    u8 var_r6;

    var_r4 = arg1;
    temp_r5 = M2C_FIELD(arg0, u32 **, 0);
    var_r6 = 0;
    if ((temp_r5 != NULL) && ((u32) *temp_r5 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        if (var_r4 != 0) {

        } else {
            var_r4 = (u32) &lbl_802D270C;
        }
        var_r5 = 0;
        var_r7 = M2C_FIELD(arg0, u32 **, 0);
        sp8 = M2C_FIELD(var_r4, s32 *, 0);
        spC = M2C_FIELD(var_r4, s32 *, 4);
        sp10 = M2C_FIELD(var_r4, s32 *, 8);
        sp14 = M2C_FIELD(var_r4, s32 *, 0xC);
        sp18 = M2C_FIELD(var_r4, s32 *, 0x10);
        sp1C = M2C_FIELD(var_r4, s32 *, 0x14);
        sp20 = M2C_FIELD(var_r4, s32 *, 0x18);
        sp24 = M2C_FIELD(var_r4, s32 *, 0x1C);
        sp28 = M2C_FIELD(var_r4, s32 *, 0x20);
        sp2C = M2C_FIELD(var_r4, s32 *, 0x24);
        sp30 = M2C_FIELD(var_r4, s32 *, 0x28);
        sp34 = M2C_FIELD(var_r4, s32 *, 0x2C);
        if ((var_r7 != NULL) && ((u32) *var_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r5 = 1;
        }
        if (var_r5 != 0) {

        } else {
            var_r7 = (u32 *) 0;
        }
        fn_800D63C8( (void *)(M2C_UNK)(var_r7) , &sp8);
    }
}
