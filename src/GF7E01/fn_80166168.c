#include "types.h"

s32 fn_8017528C(void);
void fn_80175298(s32 arg0);
void fn_801818A4(void);
void fn_8016EE34(u32 dst, u32 src0, u32 src1, s32 n);
void DCFlushRange(u32 addr, u32 size);

void fn_80166168(u8 *arg0, u8 *arg1, u8 *arg2, u32 *arg3, u32 *arg4) {
    *arg3 = fn_8017528C();
    fn_80175298(*arg3 + (arg0[0x67] * (*(u16 *) (arg0 + 0x64) * 4)));
    fn_801818A4();
    fn_8016EE34(*(u32 *) (arg0 + 0x60), (u32) arg1, *arg3, *(u16 *) (arg0 + 0x64));
    if (*(u16 *) (arg0 + 0x6C) != 0) {
        *arg4 = fn_8017528C();
        fn_80175298(*arg4 + (arg0[0x6F] * (*(u16 *) (arg0 + 0x6C) * 4)));
        fn_801818A4();
        fn_8016EE34(*(u32 *) (arg0 + 0x68), (u32) arg2, *arg4, *(u16 *) (arg0 + 0x6C));
    }
    DCFlushRange(*arg3, (*(u16 *) (arg0 + 0x64) * 3) << 2);
    DCFlushRange(*arg4, (*(u16 *) (arg0 + 0x6C) * 3) << 2);
}
