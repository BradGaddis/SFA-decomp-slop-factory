#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1378;
__declspec(section ".data") extern const f32 lbl_11_rodata_1388;
__declspec(section ".data") extern f32 lbl_11_rodata_13B8;
__declspec(section ".data") extern f32 lbl_11_rodata_13BC;
extern M2C_UNK lbl_802A2B60;

void fn_11_2C230(u8 *arg0, f32 farg1) {
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    f32 var_f31;
    s16 sp8;

    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100) && ((s16) M2C_FIELD(arg0, s16 *, 0x176) != 7)) {
        var_f31 = M2C_BITWISE(f32, fn_80070A88(0x15ABU, (u32) (arg0 + 0x124), lbl_11_rodata_1378, farg1));
        if ((var_f31 > lbl_11_rodata_1388) != 0) {
            fn_80162610(1);
            if ((s16) M2C_FIELD(arg0, s16 *, 0x178) > 0) {
                fn_8008ABF4((u32) (arg0 + 0x148), lbl_11_rodata_1378, lbl_11_rodata_1378, lbl_11_rodata_1378, lbl_11_rodata_13B8);
                var_f31 *= lbl_11_rodata_13BC;
            }
            sp8 = M2C_FIELD(arg0, s16 *, 0x17E);
            spA = M2C_FIELD(arg0, s16 *, 0x17C);
            spC = 0;
            fn_800134B4(M2C_BITWISE(f32, fn_800139B8((u32) &sp10, (u32) &sp8, 2U, 0U)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_80016D70(0x15ABU, (u32) &sp10, var_f31);
            if ((s16) M2C_FIELD(arg0, s16 *, 0x178) > 0) {
                fn_8008ABB4();
            }
        }
    }
}
