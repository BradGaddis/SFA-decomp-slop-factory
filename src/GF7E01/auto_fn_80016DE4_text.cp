#include "types.h"

extern "C" {

extern u8 lbl_8029B1F0[];
extern u32 fn_80169320(u32, u32);
extern void fn_80014E84(void*, u32, int, u32);
extern void fn_8015D214(void*);
extern void fn_801621B0(u32, f32);

void fn_80016DE4(u32 arg0, u32 arg1, u32 arg2, f32 arg3) {
    if (fn_80169320((u32)arg0, arg1) != 0) {
        fn_80014E84(lbl_8029B1F0, arg2, 4, arg1);
        fn_8015D214(lbl_8029B1F0);
        fn_801621B0((u32)arg0, arg3);
    }
}

}
