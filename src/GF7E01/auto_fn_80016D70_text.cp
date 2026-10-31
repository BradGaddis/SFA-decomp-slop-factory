#include "types.h"

extern "C" {

extern u8 lbl_8029B230[];
extern u32 fn_80169320(u32, u32);
extern void fn_80011CCC(void*, u32);
extern void fn_8015D214(void*);
extern void fn_801621B0(u32, f32);

void fn_80016D70(u32 arg0, u32 arg1, f32 arg2) {
    if (fn_80169320((u32)arg0, arg1) != 0) {
        fn_80011CCC(lbl_8029B230, arg1);
        fn_8015D214(lbl_8029B230);
        fn_801621B0((u32)arg0, arg2);
    }
}

}
