#include "types.h"

u32 fn_8001DBB8(u32);                               /* extern */
void fn_8012670C();                                 /* extern */
void fn_80126758(s32);                              /* extern */
void fn_80126778(s32);                              /* extern */
extern s32 lbl_803854D4;

s32 fn_800B4B6C(void) {
    u32 temp_r3;
    s32 i;

    temp_r3 = fn_8001DBB8(0);
    if (temp_r3 == 0) {
        return 0;
    }
    if (M2C_FIELD(temp_r3, s16 *, 0xDE) <= 0) {
        return 0;
    }
    fn_8012670C();
    fn_80126778(0x4B);
    fn_80126758(0x4B);
    for (i = lbl_803854D4; i > 0; i--) {
    }
    return 0;
}
