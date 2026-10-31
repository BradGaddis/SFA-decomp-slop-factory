#include "types.h"

void fn_8018A7C0(f32, u16, u16, u32, u32, u8 *);
s32 fn_8018AF44();
void fn_8018B01C();
void DCFlushRange();

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;

u32 fn_800C3C98(u32 arg0, u32 arg1, u32 arg2) {
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 != 0) {
        if ((s32) arg1 < 0) {
            return var_r3;
        }
        {
            fn_8018A7C0(*(f32 *) (var_r3 + 0x38), (u16) arg2, (u16) arg1, 0, 0, (u8 *) (var_r3 + 0x48));
            if (fn_8018AF44(var_r3 + 0x48) == 0) {
                fn_8018B01C(var_r3 + 0x48);
            }
            *(u8 *) ((u8 *) &lbl_802FD048 + (*(s32 *) (var_r3 + 0x48) * 0x48) + 0x3A) = 1;
            *(u8 *) ((u8 *) &lbl_802FD048 + (*(s32 *) (var_r3 + 0x48) * 0x48) + 0x3B) = 0x7F;
            DCFlushRange(*(u8 **) ((u8 *) &lbl_80301848 + (*(s32 *) (var_r3 + 0x48) * 4)) + 0x138, 0xF4);
        }
    }
}
