#include "types.h"
extern u32 sp;

u32 TRK_main();                                     /* extern */
__declspec(section ".data") extern M2C_UNK gTRKCPUState;

u32 InitMetroTRK(u32 arg0, u32 arg1, u32 arg2, u32 arg_sp0) {
    u16 s0;
    void *temp_r3;

    u32 saved_reg_lr;
    arg_sp0 = arg0;
    M2C_FIELD(&gTRKCPUState, void **, 4) = (void *) sp;
    M2C_FIELD(&gTRKCPUState, u32 *, 0xC) = arg_sp0;
    M2C_FIELD(&gTRKCPUState, s32 *, 0x84) = (s32) saved_reg_lr;
    M2C_FIELD(&gTRKCPUState, s32 *, 0x80) = (s32) saved_reg_lr;
    M2C_FIELD(&gTRKCPUState, s32 *, 0x88) = (s32) M2C_ERROR(/* unknown instruction: mfcr $r4 */);
    M2C_ERROR(/* unknown instruction: mfmsr $r4 */);
    TRKSaveExtended1Block(M2C_ERROR(/* unknown instruction: mtmsr $r3 */), M2C_ERROR(/* unknown instruction: mtsrr1 $r4 */), arg2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    M2C_ERROR(/* unknown instruction: mtspr IABR, $r0 */);
    M2C_ERROR(/* unknown instruction: mtspr DABR, $r0 */);
    temp_r3 = (void *) (InitMetroTRKCommTable(M2C_ERROR(/* Read from unset register $r5 */)));
    if (temp_r3 == (void *)1) {
        return (u32) temp_r3;
    }
    return TRK_main();
}
