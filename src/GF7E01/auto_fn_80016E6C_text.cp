#include "types.h"

extern "C" {

__declspec(section ".data") extern u8 lbl_8029B1B0;
extern u32 fn_80169320(u32, u32);
extern void fn_80011CCC(void*, u32);
extern void fn_8015D214(void*);
extern void fn_80162108(u32);

void fn_80016E6C(u32 arg0, u32 arg1) {
    if (fn_80169320((u32)arg0, arg1) != 0) {
        fn_80011CCC(&lbl_8029B1B0, arg1);
        fn_8015D214(&lbl_8029B1B0);
        fn_80162108((u32)arg0);
    }
}

}
