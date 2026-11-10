#include "types.h"

s32 fn_8019094C(u32 arg0, s8 *arg1, s32 arg2, s8 *arg3)
{
    s32 flag = 0;
    s32 i = 0;

    *arg3 = flag;
    for (i = 0; i <= arg2; i++) {
        while ((*arg1 == 9) || (*arg1 == 0x20) || (*arg1 == 0x2C) || (*arg1 == 0xA) || (*arg1 == 0xD) || (*arg1 == 0x2F)) {
            if ((*arg1 == 0xA) || (*arg1 == 0xD) || (*arg1 == 0x2F)) {
                return flag;
            }
            arg1++;
        }
        while ((*arg1 != 9) && (*arg1 != 0x20) && (*arg1 != 0x2C) && (*arg1 != 0xD) && (*arg1 != 0xA)) {
            if (i == arg2) {
                *arg3++ = *arg1++;
            } else {
                arg1++;
            }
        }
        if (i == arg2) {
            *arg3 = 0;
            return 1;
        }
    }
    return flag;
}
