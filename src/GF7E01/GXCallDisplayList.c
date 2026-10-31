#include "types.h"

extern void *__GXData;
extern void fn_80158358(void);
extern void fn_801584A8(void);

void GXCallDisplayList(u32 arg0, u32 arg1) {
    if (*(u32 *) ((u8 *) __GXData + 0x5AC) != 0) {
        fn_80158358();
    }
    if (*(u32 *) ((u8 *) __GXData) == 0) {
        fn_801584A8();
    }
    *(u8 *) 0xCC008000 = 0x40;
    *(u32 *) 0xCC008000 = arg0;
    *(u32 *) 0xCC008000 = arg1;
}
