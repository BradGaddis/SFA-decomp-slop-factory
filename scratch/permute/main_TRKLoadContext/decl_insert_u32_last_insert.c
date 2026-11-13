#include "types.h"

u32 TRKLoadContext(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 temp_r5;
    u32 b0;

    temp_r5 = M2C_FIELD(arg0, u16 *, 0x1A2);
    if (temp_r5 & 2) {
        M2C_FIELD(arg0, u16 *, 0x1A2) = (u16) (temp_r5 & 0xFFFFFFFD);
    }
    M2C_ERROR(/* unknown instruction: mtcrf 0xff, $r4 */);
    M2C_ERROR(/* unknown instruction: mtxer $r4 */);
    M2C_ERROR(/* unknown instruction: mfmsr $r4 */);
    M2C_ERROR(/* unknown instruction: mtmsr $r4 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x1, $r2 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x2, $r4 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x3, $r4 */);
    return TRKInterruptHandler();
}
