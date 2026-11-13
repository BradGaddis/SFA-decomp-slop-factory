#include "types.h"

extern s32 fn_11_3D610();                               /* extern */
extern u64 fn_11_41E04();                 /* extern */

void fn_11_3C120(u8 *arg0, s32 arg1) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    s32 temp_r3;

    if (((s16) M2C_FIELD(arg0, s16 *, 0xF4) > 0) && ((temp_r3 = fn_11_3D610(arg1), fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), temp_r3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)), ((temp_r3 == 1) != 0)) || (temp_r3 == 3))) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0xC0) != 0U) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0xE0) > 0) {

            }
            fn_8010A730(&arg_sp10, (s32) (u32) fn_11_41E04(&arg_sp10, arg0 + 0x40));
            return;
        }
        fn_8010A61C(0, (s32) arg0, M2C_ERROR(/* Read from unset register $r5 */));
    }
}