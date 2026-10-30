#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8_data_B30;

void *fn_8_7B70(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, M2C_UNK **, 4) = &lbl_8_data_B30;
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
