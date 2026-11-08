#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FCB48;
extern const f32 lbl_8038AF98;

u32 fn_8018A130(u32 arg0, u32 arg1) {
    f32 var_f31;
    s32 var_r29;
    void *temp_r28;
    u32 var_r27;
    s16 temp_r4;

    M2C_FIELD(arg1, u16 *, 6) = 0U;
    var_f31 = lbl_8038AF98;
    var_r27 = arg0;
    var_r29 = 0;
loop_1:
    temp_r28 = (u8 *)&lbl_802FCB48 + ((s16) var_r27 << 5);
    if (fn_8018A220((s32) (s16) var_r27) == 0U) {
        return 0x80000007U;
    }
    temp_r4 = M2C_FIELD(temp_r28, s16 *, 0xA);
    if (temp_r4 != -1) {
        *((u8 *) (arg1) + (M2C_FIELD(arg1, u16 *, 6) + 8)) = (s8) temp_r4;
        *((u8 *) (arg1) + (M2C_FIELD(arg1, u16 *, 6) + 0x28)) = (s8) var_r27;
        M2C_FIELD(arg1, u16 *, 6) = (u16) (M2C_FIELD(arg1, u16 *, 6) + 1);
    }
    var_r27 = (u32) M2C_FIELD(M2C_FIELD(temp_r28, void **, 0), s16 *, 4);
    var_f31 *= M2C_FIELD(temp_r28, f32 *, 4);
    var_r29 = var_r29 + (M2C_FIELD(temp_r28, s16 *, 8) - 0x40);
    if ((s16) var_r27 < 0) {
        M2C_FIELD(arg1, f32 *, 0) = var_f31;
        M2C_FIELD(arg1, s16 *, 4) = (s16) (var_r29 + 0x40);
        return 0U;
    }
    goto loop_1;
}