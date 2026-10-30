#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;

M2C_UNK **fn_8_4A6C(M2C_UNK **arg0, s16 arg1) {
    if (arg0 != NULL) {
        *arg0 = &lbl_8_data_1334;
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
