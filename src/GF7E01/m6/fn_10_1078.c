#include "types.h"

void fn_8003CB48(void* ptr, u32 value);
void fn_800ACD5C(void* p);
void fn_80177900(u32 a, u32 b);
void fn_10_1D78(void* p);

void fn_10_1078(void* p) {
    u8* self = (u8*)p;

    if (*(s32*)(self + 0x254) == 0) {
        if (*(s32*)(self + 0x34) >= 2) {
            fn_800ACD5C(p);
            if (*(s8*)(self + 0x78) != 0) {
                fn_10_1D78(p);
            }
        }
        if (*(s8*)(self + 0x7C) != 0) {
            fn_8003CB48(*(void**)(self + 0x3C), 0);
            fn_8003CB48(*(void**)(self + 0x40), 0);
        }
        fn_8003CB48(*(void**)(self + 0x48), 0);
    }
    fn_80177900(3, 1);
}
