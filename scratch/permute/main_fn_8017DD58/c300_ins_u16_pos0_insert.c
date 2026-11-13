#include "types.h"

u32 fn_8017DD58(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 s0;
    void *temp_r3;
    void *temp_r3_2;
    void *var_r31;

    temp_r3_2 = (void *)(fn_8017C340(M2C_FIELD(arg0, s32 *, 0xC) + 0x70));
    var_r31 = temp_r3_2;
    if (temp_r3_2 == NULL) {
        var_r31 = (void *)(arg0 + 0x4C);
    }
    if (M2C_FIELD(M2C_FIELD(var_r31, void **, 0), u32 (**)(void *), 0x24)(var_r31) == 0U) {
        M2C_FIELD(var_r31, s16 *, 0x20) = (s16) (M2C_FIELD(var_r31, s16 *, 0x20) + 1);
        return (u32) var_r31;
    }
    temp_r3 = (void *)(fn_8017DE44(arg0, arg1));
    M2C_FIELD(M2C_FIELD(temp_r3, void **, 0), M2C_UNK (**)(u32, u32), 0x18)(arg3, arg4);
    M2C_FIELD(M2C_FIELD(temp_r3, void **, 0), M2C_UNK (**)(void *, u32), 0x14)(temp_r3, arg2);
    M2C_FIELD(temp_r3, u32 *, 0x14) = arg5;
    if (fn_8017C99C(M2C_FIELD(arg0, u32 *, 4), (u32) temp_r3) != 0) {
        goto done;
    }
    temp_r3 = 0;
done:
    return (u32) temp_r3;
}
