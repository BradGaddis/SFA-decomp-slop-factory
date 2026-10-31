#include "types.h"

s32 fn_21_6080(u32 arg0, s32 arg1) {
    switch (arg0) {
    case 0:
        if ((arg1 >= 4) && (arg1 <= 7)) {
            return 1;
        }
        return 0;
    case 1:
        return (u8)(arg1 <= 7);
    case 2:
        return (u8)(arg1 <= 0xF);
    case 3:
        return arg1 > 7;
    case 11:
        return (u8)arg1;
    case 12:
        return ((s32)(arg1 | ~-arg1)) < 0 ? 0x7F : 0;
    case 13:
        return (arg1 <= 1) ? 0x7F : 0;
    case 14:
        return (arg1 <= 2) ? 0x7F : 0;
    case 15:
        return (arg1 <= 3) ? 0x7F : 0;
    case 16:
        return (arg1 <= 4) ? 0x7F : 0;
    case 17:
        return (arg1 <= 5) ? 0 : 0x7F;
    case 18:
        return (arg1 <= 6) ? 0 : 0x7F;
    case 19:
        return (arg1 <= 7) ? 0 : 0x7F;
    default:
        return 0;
    }
}
