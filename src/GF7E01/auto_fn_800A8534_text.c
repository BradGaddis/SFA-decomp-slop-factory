#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D1C40;
__declspec(section ".data") extern M2C_UNK lbl_802D1CA0;

u32 fn_800A8534(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    s16 sp8;
    u32 temp_r4;
    u32 temp_r0;
    u32 temp_r5;
    u32 *var_r29;
    u32 var_r28;

    if (arg0 == 0) {
        return 0U;
    }
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x18);
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x1C);
    var_r29 = (u32 *) arg0;
    var_r28 = 0;
    while ((temp_r0 = *var_r29) != 0) {
        if ((s32) temp_r0 == -1) {
            return var_r28;
        }
        sp8 = (s16) temp_r0;
        temp_r4 = temp_r0 & 0xE0000000;
        temp_r5 = ((u32) M2C_FIELD(var_r29, M2C_UNK *, 0) >> 0x10U) & 0x1FFF;
        switch (temp_r4) {
        case 0:
        case 0x20000000:
            var_r28 = fn_801EFB1C((f32) var_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
            break;
        case 0x60000000:
            var_r28 = fn_801EFB1C((f32) var_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
            break;
        case 0x80000000:
            var_r28 = fn_801EFB1C((f32) var_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
            break;
        case 0xC0000000:
            fn_800A70F4(M2C_FIELD(&lbl_802D1CA0, f32 *, 0x18), M2C_FIELD(&lbl_802D1CA0, f32 *, 0x1C));
            var_r28 = (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26) + (fn_800A7084(&sp8) + var_r28);
            break;
        }
        var_r29++;
    }
    return var_r28;
}
