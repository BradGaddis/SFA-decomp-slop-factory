#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80335F60;

s32 fn_80195A3C(void) {
    s32 x = M2C_FIELD(&lbl_80335F60, s32 *, 0x17C);

    switch (x) {
    case 1:
    case 2:
    case 3:
        return M2C_FIELD(&lbl_80335F60, s32 *, 0x78);
    }
    return -1;
}
