#include "types.h"
extern "C" {
extern u8 lbl_80298498[];
extern void free(void *);
}
extern "C" s32 fn_801EF0E0(u32 *arg0, s16 arg1) throw() {
    if (arg0 != 0) {
        arg0[0] = (u32)lbl_80298498;
        if ((arg1 > 0 && arg0 != 0) != 0) {
            free(arg0);
        }
    }
    return (s32)arg0;
}
