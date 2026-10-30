#include "types.h"

extern void* fn_80146114(void);
extern void fn_80146130(void* p);
extern void fn_801460E4(void* p);

void fn_80145FBC(void) {
    u8* p;

    for (p = fn_80146114(); p != NULL; p = fn_80146114()) {
        if (*(u32*)(p + 0xC) != 0) {
            if (*(void**)(p + 0x10) != NULL) {
                ((void (*)(void*))*(void**)(p + 0x10))(p);
            }
            fn_80146130(p);
            fn_801460E4(p);
        }
    }
}
