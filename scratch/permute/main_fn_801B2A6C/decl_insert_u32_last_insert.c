#include "types.h"

u32 fn_801B2A6C(u32 arg0) {
    s32 var_r28;
    s32 var_r29;
    s8 *temp_r26;
    s8 *var_r31;
    u32 var_r30;
    u32 var_r4;
    u32 b0;
    u64 temp_ret;
    void *temp_r27;

    temp_r26 = (signed char *)(arg0 + 0x78);
    var_r28 = 0;
    temp_r27 = (void *)(arg0 + 0x44);
    var_r30 = arg0;
    var_r31 = temp_r26;
    var_r4 = M2C_FIELD(arg0, u32 *, 0x2E8);
    M2C_FIELD(arg0, u32 *, 0x68) = var_r4;
    M2C_FIELD(arg0, s32 *, 0x64) = (s32) (arg0 + 0xCC0);
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    var_r29 = M2C_FIELD(arg0, s32 *, 0x348) * 4;
    M2C_FIELD(arg0, s32 *, 0xA0) = var_r29;
    do {
        if (var_r29 < 0) {
            M2C_FIELD(temp_r27, s32 *, 0x1C) = (s32) (var_r30 + 0x680);
            temp_ret = M2C_FIELD(arg0, u64 (**)(u32, void *), 0x131C)(arg0, temp_r27);
            var_r4 = (u32) temp_ret;
            *var_r31 = temp_ret;
        }
        var_r28 += 1;
        var_r29 *= 2;
        var_r30 += 0x100;
        var_r31 += 1;
    } while (var_r28 < 6);
    fn_801B0718(temp_r26, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
    return 0U;
}
