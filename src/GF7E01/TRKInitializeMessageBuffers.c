#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80382010;

s32 TRKInitializeMessageBuffers(void) {
    M2C_UNK *var_r30;
    s32 var_r29;

    var_r30 = &lbl_80382010;
    var_r29 = 0;
    do {
        fn_801EB6D0();
        fn_801EB6C8();
        M2C_FIELD(var_r30, s32 *, 4) = 0;
        fn_801EB6C0();
        var_r29 += 1;
        var_r30 += 0x890;
    } while (var_r29 < 3);
    return 0;
}
