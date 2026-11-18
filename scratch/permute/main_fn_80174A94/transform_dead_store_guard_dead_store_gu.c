#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0A0;
__declspec(section ".data") extern M2C_UNK lbl_802FB018;
extern u32 lbl_80385790;
extern u32 lbl_803869C4;
extern M2C_UNK lbl_803869C8;
extern const f32 lbl_8038ADB8;

void fn_80174A94(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    s32 temp_r0;
    u32 temp_r31;
    u32 __attribute__((aligned(16))) b0;
    s32 temp_r0_2;

    temp_r0 = arg0 & 0x300;
    M2C_FIELD(&lbl_802FB018, s32 *, 0x14) = (s32) ((arg0 >> 4U) & 3);
    M2C_FIELD(&lbl_802FB018, s32 *, 0x18) = (s32) M2C_ERROR(/* Read from unset register $r4 */);
    if (M2C_FIELD(&lbl_802FB018, s32 *, 0x18)) M2C_FIELD(&lbl_802FB018, s32 *, 0x1C) = (s32) M2C_ERROR(/* Read from unset register $r6 */);
    M2C_FIELD(&lbl_802FB018, s32 *, 0x20) = (s32) M2C_ERROR(/* Read from unset register $r5 */);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0x0:                                       /* switch 1 */
        M2C_FIELD(&lbl_802FB018, u32 *, 0) = 0x140U;
        break;
    case 0x100:                                     /* switch 1 */
        M2C_FIELD(&lbl_802FB018, u32 *, 0) = 0x280U;
        break;
    case 0x200:                                     /* switch 1 */
        M2C_FIELD(&lbl_802FB018, u32 *, 0) = 0x200U;
        break;
    }
    temp_r0_2 = arg0 & 0xC00;
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 0x0:                                       /* switch 2 */
        M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0xE0U;
        break;
    case 0x400:                                     /* switch 2 */
        M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0x1C0U;
        break;
    case 0x800:                                     /* switch 2 */
        M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0x1C0U;
        break;
    case 0xC00:                                     /* switch 2 */
        M2C_FIELD(&lbl_802FB018, u32 *, 4) = 0x1C0U;
        break;
    }
    temp_r31 = (((u16) M2C_FIELD(&lbl_802FB018, u32 *, 0) + 0xF) & 0xFFF0) * M2C_ERROR(/* Read from unset register $r10 */) * 2;
    M2C_FIELD(&lbl_802FA0A0, f32 *, 0) = (f32) (lbl_8038ADB8 - (f32) ((u32) M2C_FIELD(&lbl_802FB018, u32 *, 0) >> 1U));
    M2C_FIELD(&lbl_802FA0A0, f32 *, 4) = (f32) (lbl_8038ADB8 - (f32) ((u32) M2C_FIELD(&lbl_802FB018, u32 *, 4) >> 1U));
    M2C_FIELD(&lbl_802FA0A0, f32 *, 8) = (f32) M2C_FIELD(&lbl_802FB018, u32 *, 0);
    M2C_FIELD(&lbl_802FA0A0, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_802FB018, u32 *, 4);
    M2C_FIELD(&lbl_803869C8, u32 *, 0) = fn_8012E820(lbl_80385790, temp_r31);
    M2C_FIELD(&lbl_803869C8, u32 *, 4) = fn_8012E820(lbl_80385790, temp_r31);
    lbl_803869C4 = M2C_FIELD(&lbl_803869C8, u32 *, 0);
    fn_80176068();
}
