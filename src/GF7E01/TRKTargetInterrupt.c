#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKCPUState;
__declspec(section ".data") extern M2C_UNK gTRKState;
__declspec(section ".data") extern M2C_UNK lbl_8029841C;
__declspec(section ".data") extern M2C_UNK lbl_8021C588;
void MWTRACE(u32, ...);

u32 TRKTargetInterrupt(s32 *arg0) {
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 var_r5;
    u32 var_r30;

    var_r30 = 0;
    temp_r0 = *arg0;
    switch (temp_r0) {
    case 3:
    case 4:
        {
            temp_cr0_eq = M2C_FIELD(&lbl_8029841C, s32 *, 0);
            if (temp_cr0_eq != 0) {
                var_r5 = 1;
                M2C_FIELD(&gTRKCPUState, s32 *, 0x1F8) = (s32) (M2C_FIELD(&gTRKCPUState, s32 *, 0x1F8) & 0xFFFFFBFF);
                if ((temp_cr0_eq != 0) && ((u16) M2C_FIELD(&gTRKCPUState, s32 *, 0x2F8) == 0xD00)) {
                    switch ((s32) M2C_FIELD(&lbl_8029841C, s32 *, 4)) { /* irregular */
                    case 0:
                        if ((u32) M2C_FIELD(&lbl_8029841C, u32 *, 8) != 0U) {
                            var_r5 = 0;
                        }
                        break;
                    case 1:
                        if (((u32) M2C_FIELD(&gTRKCPUState, u32 *, 0x80) >= (u32) M2C_FIELD(&lbl_8029841C, u32 *, 0xC)) && ((u32) M2C_FIELD(&gTRKCPUState, u32 *, 0x80) <= (u32) M2C_FIELD(&lbl_8029841C, u32 *, 0x10))) {
                            var_r5 = 0;
                        }
                        break;
                    }
                }
                if (var_r5 != 0) {
                    M2C_FIELD(&lbl_8029841C, s32 *, 0) = 0;
                } else {
                    M2C_FIELD(&lbl_8029841C, s32 *, 0) = 1;
                    MWTRACE(1U, &lbl_8021C588);
                    M2C_FIELD(&gTRKCPUState, s32 *, 0x1F8) = (s32) (M2C_FIELD(&gTRKCPUState, s32 *, 0x1F8) | 0x400);
                    if (((s32) M2C_FIELD(&lbl_8029841C, s32 *, 4) == 0) || ((s32) M2C_FIELD(&lbl_8029841C, s32 *, 4) == 0x10)) {
                        M2C_FIELD(&lbl_8029841C, u32 *, 8) = (u32) (M2C_FIELD(&lbl_8029841C, u32 *, 8) - 1);
                    }
                    M2C_FIELD(&gTRKState, s32 *, 0x98) = 0;
                }
            }
            if ((s32) M2C_FIELD(&lbl_8029841C, s32 *, 0) == 0) {
                M2C_FIELD(&gTRKState, s32 *, 0x98) = 1;
                var_r30 = fn_801EB6D8(0x90U);
            }
        break;
        }
    }
    return var_r30;
}
