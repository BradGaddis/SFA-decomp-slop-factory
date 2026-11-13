#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1378;
__declspec(section ".data") extern f32 lbl_11_rodata_1388;
__declspec(section ".data") extern f32 lbl_11_rodata_13B8;
extern M2C_UNK lbl_802A2B60;

void fn_11_2C230(u8 *arg0) {
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100) {
        goto block_7;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x176) == 7) {
        goto block_7;
    }
    if (!(fn_80070A88((void *)0x15AB, (s32) (arg0 + 0x124), (s32) &lbl_11_rodata_1378) > lbl_11_rodata_1388)) {
        goto block_7;
    }
    fn_80162610(1);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x178) <= 0) {
        goto block_5;
    }
    fn_8008ABF4((s32) (arg0 + 0x148), (s32) &lbl_11_rodata_13B8, (s32) &lbl_11_rodata_1378, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
block_5:
    sp8 = M2C_FIELD(arg0, s16 *, 0x17E);
    spA = M2C_FIELD(arg0, s16 *, 0x17C);
    spC = 0;
    fn_800139B8((s32) &sp10, (s32) &sp8, 2, 0);
    fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_80016D70(0x15AB, (s32) &sp10, M2C_ERROR(/* Read from unset register $r5 */));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x178) <= 0) {
        goto block_7;
    }
    fn_8008ABB4();
block_7:
    return;
}