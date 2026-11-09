#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern const f32 lbl_80387438;
extern const f32 lbl_80387448;
extern u32 fn_80091A44(s32, s32, s32, s32, s32, f32, f32);
extern s32 fn_8001EEC0(u32, u32);

u32 fn_8003A468(u32 arg0, u32 arg1) {
    f32 temp_f2;
    s32 temp_r3;

    if (M2C_FIELD(arg0, f32 *, 0xEC) <= lbl_80387438) {
        return 0U;
    }
    temp_r3 = fn_8001EEC0(arg1, arg1);
    if (temp_r3 <= 0) {
        return 0U;
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 6)) {
        M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_80387438;
    } else {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0xEC);
        if (temp_f2 > (f32) temp_r3) {
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) (temp_f2 - (f32) temp_r3);
        } else {
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_80387438;
        }
    }
    if ((M2C_FIELD(arg0, s16 *, 0x104) < 4) && (M2C_FIELD(arg0, s16 *, 0x106) <= 0)) {
        M2C_FIELD(arg0, s16 *, 0x106) = (s16) ((fn_80015AFC(0U) & 3) + 5);
        fn_80091A44((s32) M2C_FIELD(arg0, s16 *, 0x104), 0xBB, 0, 0, 0, lbl_80387448, lbl_80387438);
    }
    return 0U;
}
