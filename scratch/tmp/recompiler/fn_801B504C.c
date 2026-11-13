#include "types.h"

typedef struct S_fn_801B504C_0 {
    u8 pad_000[0x4];
    s32 f_004;
    s32 f_008;
    u8 pad_00C[0x244];
    s32 f_250;
    s32 f_254;
} S_fn_801B504C_0;
extern s32 fn_801B73DC(s32);
extern u8 lbl_8036A590[];

s32 fn_801B504C(void *arg0, s32 arg1, s32 arg2) {
    if (fn_801B73DC((s32) arg0) != 0) {
        M2C_FIELD(lbl_8036A590, s32 *, 8) = 0xFF030203;
        if (((M2C_UNK (*)(s32)) M2C_FIELD(lbl_8036A590, M2C_UNK (**)(s32), 0)) != NULL) {
            M2C_FIELD(lbl_8036A590, M2C_UNK (**)(s32), 0)(M2C_FIELD(lbl_8036A590, s32 *, 4));
        }
        return -0xFCFDFD;
    }
    M2C_FIELD(arg0, s32 *, 0x250) = arg1;
    M2C_FIELD(arg0, s32 *, 0x254) = arg2;
    return 0;
}
