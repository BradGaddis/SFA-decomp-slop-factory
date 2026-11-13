#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227EB0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385B14;

void fn_8005DF68(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    f32 var_f1;
    s32 temp_ret;

    var_f1 = farg0;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 8) {
        return;
    }
    if ((u32) lbl_80385B14 >= 4U) {
        fn_80059348(arg0, arg1, arg2, arg3, (u32) ((u8 *)&lbl_80227EB0 + 0x10), (u32) ((u8 *)&lbl_80227EB0 + 0x150), (u32) ((u8 *)&lbl_80227EB0 + 0x990), var_f1, M2C_ERROR(/* Read from unset register $f2 */));
        return;
    }
    if ((M2C_FIELD & 0xFF)(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        temp_ret = fn_80101F3C((s32) lbl_80385B14);
        var_f1 = (*( f32 *)(void *)&(temp_ret));
        if (temp_ret == 0) {
            return;
        }
    }
    if ((s32) arg0 != 6) {
        if (((s32) arg0 < 6) && ((s32) arg0 < 4)) {
            if ((s32) arg0 < 0) {

            } else if (((s8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (arg0 * 0x48)), u8 *, 0x16) == 0) && ((u32) lbl_80385B14 != arg0)) {
                fn_8005AE7C(arg0, arg1, arg2, arg3, (u32) ((u8 *)&lbl_80227EB0 + 0x10), (u32) ((u8 *)&lbl_80227EB0 + 0x150), (u32) ((u8 *)&lbl_80227EB0 + 0x990), arg4, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            }
        }
    } else {
        fn_8005AE7C(arg0, arg1, arg2, arg3, (u32) ((u8 *)&lbl_80227EB0 + 0x10), (u32) ((u8 *)&lbl_80227EB0 + 0x150), (u32) ((u8 *)&lbl_80227EB0 + 0x990), arg4, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    }
}