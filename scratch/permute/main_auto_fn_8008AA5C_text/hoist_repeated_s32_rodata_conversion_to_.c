#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802C0328;
extern s16 lbl_80385EC8;

void fn_8008A798(u32, u32, u32, u32, u32, s32, s32, s32, s32, s32, f32);

void fn_8008AA5C(u32 arg0, u32 arg1) {
    s32 var_r27;
    s32 var_r29;
    s32 var_r28;
    s16 temp_r3;
    s32 var_r30;
    s32 var_r4;
    s8 byte;

    var_r27 = 0;
    temp_r3 = M2C_FIELD(arg1, s16 *, 8);
    if (temp_r3 & 0x20) {
        if (temp_r3 & 0x40) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 2U) {
                var_r27 = 1;
            }
        } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 4U) {
            var_r27 = 3;
        } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 3U) {
            var_r27 = 1;
        }
    }
    var_r30 = 0;
    var_r29 = 0;
    var_r28 = 0;
    while (var_r28 < (s32) M2C_FIELD(arg1, s16 *, 0x12)) {
        var_r4 = (s8) M2C_FIELD(arg1, u8 *, 6);
        if (var_r4 != 6) {
        } else {
            var_r4 += var_r28 % 3;
        }
        byte = *(s8 *) ((u8 *) &lbl_802C0328 + (lbl_80385EC8 >> 3));
        if (!(byte & (1 << (lbl_80385EC8 & 7))) && !(var_r28 & var_r27)) {
            fn_8008A798(arg0, (u32) var_r4,
                        M2C_FIELD(arg1, s32 *, 0x14) + var_r29,
                        M2C_FIELD(arg1, s32 *, 0x18) + var_r30,
                        2U,
                        (s32) M2C_FIELD(arg1, s16 *, 0),
                        (s32) M2C_FIELD(arg1, s16 *, 0xA),
                        (s32) M2C_FIELD(arg1, s16 *, 0xC),
                        var_r28, a = (s32) lbl_80385EC8;   /* once, before the first call that uses it */,
                        M2C_FIELD(arg1, f32 *, 0x24));
        }
        var_r30 += 6;
        var_r29 += 0xC;
        var_r28 += 1;
        lbl_80385EC8 = (s16) (lbl_80385EC8 + 1);
    }
}
