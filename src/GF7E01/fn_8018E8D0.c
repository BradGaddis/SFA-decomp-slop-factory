#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern void fn_801488D8(void *p, s32 flag);

void fn_8018E8D0(u32 arg0) {
    void *temp_r3_3;
    u8 *temp_r28;
    u32 temp_r3;
    u16 temp_r0;
    s32 var_r29;
    s32 var_r27;

    temp_r28 = (u8 *)&lbl_80328460 + 0x10;
    M2C_FIELD(((u8 *)&lbl_80328460 + (M2C_FIELD(arg0, s32 *, 4) * 0x114)), s32 *, 0xE8) = 1;
    temp_r3 = M2C_FIELD(arg0, s32 *, 4) * 0x114;
    temp_r0 = *(u16 *)(temp_r28 + temp_r3);
    if (temp_r0 == 1) {
        var_r27 = 0;
        var_r29 = 0;
        while (var_r27 < (s8) M2C_FIELD(((u8 *)&lbl_80328460 + (M2C_FIELD(arg0, s32 *, 4) * 0x114)), u8 *, 0x47)) {
            temp_r3_3 = *(void **)((u8 *)&lbl_80328460 + (M2C_FIELD(arg0, s32 *, 4) * 0x114) + var_r29 + 0x4C);
            if (temp_r3_3 != NULL) {
                fn_801488D8(temp_r3_3, 0);
            }
            var_r29 += 4;
            var_r27 += 1;
        }
        *(u16 *)(temp_r28 + (M2C_FIELD(arg0, s32 *, 4) * 0x114)) = 2;
    } else if (temp_r0 != 4) {
        *(u16 *)(temp_r28 + temp_r3) = 5;
    }
}
