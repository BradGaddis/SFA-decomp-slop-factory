#include "types.h"

s32 fn_80135E18(void *, M2C_UNK, void *, M2C_UNK, f32); /* extern */
extern void fn_8018FEC8();
__declspec(section ".data") extern M2C_UNK lbl_80328460;
__declspec(section ".data") extern M2C_UNK lbl_8032A640;
extern s32 lbl_80386B30;
extern const f32 lbl_8038B030;
extern const f32 lbl_8038B034;

u32 fn_8018DA10(u32 arg0, u32 arg1, u32 arg2) {
    s32 __attribute__((aligned(16))) temp_r25;
    s32 __attribute__((aligned(16))) temp_r3_2;
    u32 *temp_r5_2;
    u8 *var_r26;
    void *__restrict temp_r24;
    void *__restrict temp_r31;
    void *__restrict temp_r3;
    void *__restrict temp_r5;
    void *__restrict temp_r7;
    u32 __attribute__((aligned(16))) var_r23;

    if (((s32) arg0 >= (s32) lbl_80386B30) || ((s32) arg0 < 0)) {
        return 0x8000000AU;
    }
  temp_r24 = (u8 *)&lbl_80328460 + temp_r25;
     temp_r25 = arg0 * 0x114;
    if ((u16) M2C_FIELD(temp_r24, u16 *, 0x10) != 0) {
        fn_8018DB88(arg0);
        var_r23 = 0U;
        var_r26 = (u8 *)&lbl_80328460 + temp_r25;
        do {
            temp_r3 = M2C_FIELD(var_r26, void **, 0x4C);
            if (temp_r3 != NULL) {
                fn_80192BD4(temp_r3);
                fn_801461C4((s32) M2C_FIELD(var_r26, void **, 0x4C));
                M2C_FIELD(var_r26, void **, 0x4C) = NULL;
            }
            var_r23 += 1;
            var_r26 += 4;
        } while (var_r23 < 2U);
    }
    temp_r5 = (u8 *)&lbl_80328460 + temp_r25;
    M2C_FIELD(temp_r5, s32 *, 0xB8) = 0;
    M2C_FIELD(temp_r5, s32 *, 0x20) = 0;
    temp_r31 = (u8 *)&lbl_80328460 + 0x8A0 + (arg0 * 0x318);
    M2C_FIELD(temp_r5, s32 *, 0xD8) = 0;
    M2C_FIELD(temp_r5, f32 *, 0xDC) = (f32) lbl_8038B030;
    M2C_FIELD(temp_r5, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r5, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r5, f32 *, 0xD0) = (f32) lbl_8038B034;
    M2C_FIELD(temp_r5, f32 *, 0xD4) = (f32) lbl_8038B030;
    M2C_FIELD(temp_r24, u16 *, 0x10) = 1U;
    M2C_FIELD(temp_r5, s32 *, 0xE8) = 0;
    if (fn_80135E18(temp_r31, 1, temp_r5, 0, lbl_8038B030) == 0) {
        return 0x80000000U;
    }
    temp_r3_2 = arg0 * 0x10;
    temp_r5_2 = (unsigned int *)((u8 *)&lbl_80328460 + 0x2160 + temp_r3_2);
    *temp_r5_2 = arg0;
    temp_r7 = (u8 *)&lbl_80328460 + 0x2160 + temp_r3_2;
    M2C_FIELD(temp_r7, u32 *, 4) = arg2;
    M2C_FIELD(temp_r7, s32 *, 8) = 3;
    M2C_FIELD(temp_r7, u32 *, 0xC) = arg1;
    fn_801363C4((u32) temp_r31, (u32) &fn_8018FEC8, (u32) temp_r5_2, (u32) ((u8 *)&lbl_8032A640 + (arg0 << 0xC) + 0x1000), 0x1000U, 0x1FU, 1U);
    fn_8013684C((u32) temp_r31);
    return 0U;
}
