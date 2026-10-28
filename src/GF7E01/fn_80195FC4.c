#include "types.h"

extern void fn_80194930(u32 arg0);
extern u32 fn_801603CC(u32 arg0, u32 arg1);

u32 fn_80195FC4(u32 arg0) {
    if (arg0 != 0) {
        if ((s32) *(u32 *) (arg0 + 0x24) != 0) {
            fn_80194930(*(u32 *) (arg0 + 0x24));
        }
        return fn_801603CC(arg0, 0x28U);
    }
    return arg0;
}
