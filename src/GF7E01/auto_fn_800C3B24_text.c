#include "types.h"

void fn_8018A878();
s32 fn_8018AF44();
void fn_8018B01C();
void DCFlushRange();

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;

void fn_800C3B24(u8 *arg0, u32 arg1, s16 arg2) {
    s32 idx;

    if ((arg0 != NULL) && ((s32) arg1 >= 0)) {
        fn_8018A878(*(u16 *) (arg0 + 0x44), (u16) arg1, arg2, 0, arg0 + 0x48, *(f32 *) (arg0 + 0x38));
        if (fn_8018AF44(arg0 + 0x48) == 0) {
            fn_8018B01C(arg0 + 0x48);
        }
        *(u8 *) ((u8 *) &lbl_802FD048 + (*(s32 *) (arg0 + 0x48) * 0x48) + 0x3A) = 1;
        *(u8 *) ((u8 *) &lbl_802FD048 + (*(s32 *) (arg0 + 0x48) * 0x48) + 0x3B) = 0x7F;
        DCFlushRange(*(u8 **) ((u8 *) &lbl_80301848 + (*(s32 *) (arg0 + 0x48) * 4)) + 0x138, 0xF4);
    }
}
