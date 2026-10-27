#include "types.h"

s32 fn_8015F430();                                  /* extern */

s32 fn_8003C9A4(s32 arg0, s32 arg1) {
    return arg0 + ((s32) (((arg1 + 1) - arg0) * (fn_8015F430() & 0x7FFF)) / 32768);
}
