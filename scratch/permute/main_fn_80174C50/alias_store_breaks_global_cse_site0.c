#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0A0;
__declspec(section ".data") extern M2C_UNK lbl_802FB018;
extern u32 lbl_80385790;
extern u32 lbl_803869C4;
extern M2C_UNK lbl_803869C8;
extern void *__restrict lbl_803869E0;
extern const f32 lbl_8038ADB8;
extern const f32 lbl_8038ADC8;
extern const f32 lbl_8038ADCC;

void fn_80174C50(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u16 temp_r0;
    u16 var_r7;
    u32 temp_r29;
    u32 temp_r6;
    u32 temp_r8;

    temp_r8 = M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(&lbl_802FB018, s32 *, 0xC) = (s32) (temp_r8 & 3);
    var_r7 = 0x1E0;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x10) = (s32) ((temp_r8 >> 2U) & 7);
    M2C_FIELD(&lbl_802FB018, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(&lbl_802FB018, s32 *, 0x14) = 0;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x18) = 0;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x1C) = 0;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x20) = 0;
    M2C_FIELD(&lbl_802FB018, u32 *, 0) = (u32) M2C_FIELD(arg0, u16 *, 4);
    M2C_FIELD(&lbl_802FB018, u32 *, 4) = (u32) M2C_FIELD(arg0, u16 *, 6);
    temp_r0 = M2C_FIELD(arg0, u16 *, 8);
    if (temp_r0 != 0x1C0) {
        *((s32 *) &var_r7) = temp_r0;
    }
    temp_r6 = (u32) M2C_FIELD(&lbl_802FB018, u32 *, 0) >> 1U;
    M2C_FIELD(&lbl_802FA0A0, f32 *, 0) = (f32) (lbl_8038ADB8 - (f32) temp_r6);
    M2C_FIELD(&lbl_802FA0A0, f32 *, 4) = (f32) (lbl_8038ADB8 - (f32) ((u32) M2C_FIELD(&lbl_802FB018, u32 *, 4) >> 1U));
    M2C_FIELD(&lbl_802FA0A0, f32 *, 8) = (f32) M2C_FIELD(&lbl_802FB018, u32 *, 0);
    M2C_FIELD(&lbl_802FA0A0, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_802FB018, u32 *, 4);
    temp_r29 = ((M2C_FIELD(arg0, u16 *, 4) + 0xF) & 0xFFF0) * var_r7 * 2;
    if (arg1 != 0) {
        fn_8012E91C(lbl_80385790, M2C_FIELD(&lbl_803869C8, u32 *, 0), 0x43300000U, temp_r6);
        fn_8012E91C(lbl_80385790, M2C_FIELD(&lbl_803869C8, u32 *, 4), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        M2C_FIELD(&lbl_803869C8, u32 *, 0) = fn_8012E820(lbl_80385790, temp_r29);
        M2C_FIELD(&lbl_803869C8, u32 *, 4) = fn_8012E820(lbl_80385790, temp_r29);
    }
    if (arg1 == 0) {
        lbl_803869C4 = M2C_FIELD(&lbl_803869C8, u32 *, 0);
    }
    fn_8017719C(lbl_8038ADC8, lbl_8038ADC8, (f32) M2C_FIELD(lbl_803869E0, u16 *, 4), (f32) M2C_FIELD(lbl_803869E0, u16 *, 8), lbl_8038ADC8, lbl_8038ADCC);
    if (arg1 == 0) {
        fn_80176068();
    }
}
