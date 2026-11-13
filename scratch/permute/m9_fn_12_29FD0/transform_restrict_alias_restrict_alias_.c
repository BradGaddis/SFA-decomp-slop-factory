#include "types.h"

extern M2C_UNK fn_80011CCC();                      /* extern */
extern void fn_12_1FE24();
extern void fn_12_24648();
extern void fn_12_24658();
extern void fn_12_24724();
extern void fn_12_24750();
__declspec(section ".data") extern s16 lbl_12_data_EF4;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_F14;
extern M2C_UNK lbl_802B2900;

u32 fn_12_29FD0(s32 arg0, void * __restrict arg1, void * __restrict arg2, s32 arg3) {
    void *self = arg1;
    s16 *var_r29;
    s16 temp_r3_2;
    s32 var_r26;
    u32 var_r27;
    u32 var_r28;
    u32 var_r30;
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x340;
        fn_8002010C(temp_r3, 4, 0xC3);
        fn_8001F4C0((void *) temp_r3, 0xBB8);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_F14;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = 0xC820;
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_24750);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_24724);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_24658);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_24648);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_12_1FE24);
        M2C_FIELD(temp_r3, s32 *, 0x334) = arg3;
        M2C_FIELD(temp_r3, s32 *, 0x330) = (s32) (fn_80015AFC(4) << 8);
        M2C_FIELD(temp_r3, s32 *, 0x32C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x324) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x322) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x326) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x328) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(self, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(self, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(self, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x10C) = (s16) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x10E) = (s16) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x110) = (s16) M2C_FIELD(arg2, s16 *, 4);
        fn_800139B8(temp_r3 + 0x114, temp_r3 + 0x10C, 0, temp_r3 + 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x104);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x108);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s16 *, 0x10C);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s16 *, 0x10E);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s16 *, 0x110);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x114);
        var_r28 = temp_r3;
        var_r29 = &lbl_12_data_EF4;
        var_r30 = temp_r3;
        var_r27 = temp_r3;
        var_r26 = 0;
        do {
            M2C_FIELD(var_r28, s16 *, 0x144) = 0;
            M2C_FIELD(var_r28, s16 *, 0x146) = 0;
            M2C_FIELD(var_r28, s16 *, 0x148) = 0;
            M2C_FIELD(var_r28, s16 *, 0x198) = 0;
            M2C_FIELD(var_r28, s16 *, 0x19A) = 0;
            M2C_FIELD(var_r28, s16 *, 0x19C) = 0;
            M2C_FIELD(var_r28, s16 *, 0x16E) = 0;
            M2C_FIELD(var_r28, s16 *, 0x170) = 0;
            M2C_FIELD(var_r28, s16 *, 0x172) = 0;
            temp_r3_2 = *var_r29;
            if (temp_r3_2 >= 0) {
                M2C_FIELD(var_r27, s16 *, 0x314) = fn_80067D2C((u32) temp_r3_2, M2C_FIELD(temp_r3, u32 *, 0x10), var_r30 + 0x1C4, 0U, 0x19FFU);
            } else {
                M2C_FIELD(var_r27, s16 *, 0x314) = -1;
            }
            var_r26 += 1;
            var_r29 += 2;
            var_r30 += 0x30;
            var_r27 += 2;
            var_r28 += 6;
        } while (var_r26 < 7);
    }
    return temp_r3;
}
