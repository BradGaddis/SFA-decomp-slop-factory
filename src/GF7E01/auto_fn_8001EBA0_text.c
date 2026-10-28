#include "types.h"
extern u32 fn_8001EB98();
extern u32 fn_8001EB9C();

M2C_UNK fn_80197BE4();                              /* extern */
extern u32 lbl_80385C98;

void fn_8001EBA0(void) {
    if ((u32) lbl_80385C98 == 0U) {
        fn_80197BCC((s32) fn_8001EB9C, 0);
        fn_80197BD8((s32) fn_8001EB98, 0);
        fn_80197BE4();
        lbl_80385C98 = 1U;
    }
}
