#include "types.h"

s32 fn_8017528C(void);
void fn_80175298(s32 arg0);
void fn_801818A4(void);
void DCFlushRange(u32 addr, u32 size);
void fn_8016EDD4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4);

void fn_80165798(u8 *arg0, u8 *arg1, u32 *arg2, u32 *arg3, f32 farg0) {
    s32 size;

    size = 4;
    if ((arg0[0x66] & 3) == 3) {
        size = 2;
    }
    *arg2 = fn_8017528C();
    fn_80175298(*arg2 + (arg0[0x67] * (size * *(u16 *) (arg0 + 0x64))));
    fn_801818A4();
    fn_8016EDD4(*(u32 *) (arg0 + 0x60), *(u32 *) (arg1 + 0x60), *arg2,
                *(u16 *) (arg0 + 0x64), farg0);
    if (*(u16 *) (arg0 + 0x6C) != 0) {
        *arg3 = fn_8017528C();
        fn_80175298(*arg3 + ((arg0[0x6F] * (size * *(u16 *) (arg0 + 0x6C))) * 2));
        fn_801818A4();
        fn_8016EDD4(*(u32 *) (arg0 + 0x68), *(u32 *) (arg1 + 0x68), *arg3,
                    *(u16 *) (arg0 + 0x6C), farg0);
    }
    DCFlushRange(*arg2, size * (*(u16 *) (arg0 + 0x64) * 3));
    DCFlushRange(*arg3, size * (*(u16 *) (arg0 + 0x6C) * 3));
}
