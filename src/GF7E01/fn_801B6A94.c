#include "types.h"

extern void *fn_801A94D4(u32, u32);
extern u32 fn_801B6B44(u32, void *);

u32 fn_801B6A94(u32 arg0, u32 *arg1, u32 *arg2) {
    u32 r;
    void *obj = fn_801A94D4(arg1[0], arg1[1]);

    if (obj == NULL) {
        return -1;
    }
    r = fn_801B6B44(arg0, obj);
    *arg2 = arg1[1] - (*(s32 (**)(void *, u32))((u8 *)(*(u32 **)obj) + 0x24))(obj, 1);
    (*(void (**)(void *, void *))((u8 *)(*(u32 **)obj) + 0xC))(obj, *(void **)obj);
    return r;
}
