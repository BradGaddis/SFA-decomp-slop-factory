#include "types.h"

void fn_801B749C(u8* e, s32 i, u32 v);

void fn_801D5B7C(u8* obj, u32* arr, s32 n) {
    u8* s = *(u8**) (obj + 0x1FB8);
    u8* e = *(u8**) s;
    s32 i;

    if (e == 0) {
        return;
    }
    for (i = 0; i < n; i++) {
        fn_801B749C(e, i, arr[i]);
    }
}
