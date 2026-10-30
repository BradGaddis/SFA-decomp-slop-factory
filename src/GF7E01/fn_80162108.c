#include "types.h"

extern f32 lbl_8038AC50;

extern void* fn_80169320(void);
extern void fn_801626CC(void*, s32, f32);

void fn_80162108(void) {
    void* obj = fn_80169320();

    if (obj != NULL) {
        fn_801626CC(obj, 0, lbl_8038AC50);
    }
}
