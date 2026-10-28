#include "types.h"

void fn_801AC1C4(u32, u32);
void fn_801AC364(u32, u32);
void fn_801ACF98(u32);
void fn_801AB718(void);
void fn_8014CB88(u32);
void fn_801461C4(u32);
void fn_801AB6F8(void);
u32 memset(u32, u32, u32);

void fn_801AC564(u32 arg0) {
    u32 p;
    s32 i;
    u32 v;

    if (arg0 != 0) {
        fn_801AC1C4(arg0, 0);
        fn_801AC364(arg0, 0);
        p = arg0;
        i = 0;
        while (i < (s8) *(u8 *)(arg0 + 2)) {
            if (*(void **)(p + 0x38) != NULL) {
                void *o = *(void **)(p + 0x38);
                void **vt = *(void ***)o;
                (*(void (**)(void *))((u8 *)vt + 0xC))(o);
            }
            if (*(u32 *)(p + 0x10) != 0) {
                fn_801ACF98(*(u32 *)(p + 0x10));
            }
            fn_801AB718();
            v = *(u32 *)(p + 8);
            if (v != 0) {
                fn_8014CB88(v);
                fn_801461C4(*(u32 *)(p + 8));
            }
            fn_801AB6F8();
            p += 4;
            i++;
        }
        memset(arg0, 0, 0xE8);
    }
}
