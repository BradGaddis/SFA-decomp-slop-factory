#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80359B08;

void fn_801A81B8(void) {
    if (((M2C_UNK (*)(s32, s32)) M2C_FIELD(&lbl_80359B08, M2C_UNK (**)(s32, s32), 0)) != NULL) {
        M2C_FIELD(&lbl_80359B08, M2C_UNK (**)(s32, s32), 0)(M2C_FIELD(&lbl_80359B08, s32 *, 4), M2C_FIELD(&lbl_80359B08, s32 *, 8));
    }
}
