#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800797EC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80084D5C(void *, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BF8B8;
extern "C" u8 lbl_80385EB1;

extern "C" u32 fn_800796A4(u32 arg0) {
    s16 *var_r7;
    s16 temp_r0;
    s32 var_ctr;
    u32 temp_r31;
    u8 *var_r8;

    temp_r31 = fn_800797EC(arg0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) lbl_80385EB1 != 0) && ((s8) M2C_FIELD(temp_r31, u8 *, 0x1FA) == 0)) {
        var_r7 = (short *)((u8 *)&lbl_802BF8B8 + 0x20);
        M2C_FIELD(temp_r31, s16 *, 0x21A) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0);
        var_r8 = (unsigned char *)(temp_r31 + 0x20);
        M2C_FIELD(temp_r31, s16 *, 0x21C) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 2);
        M2C_FIELD(temp_r31, s16 *, 0x21E) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 4);
        M2C_FIELD(temp_r31, s16 *, 0x220) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 6);
        M2C_FIELD(temp_r31, s16 *, 0x222) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 8);
        M2C_FIELD(temp_r31, s16 *, 0x224) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0xA);
        M2C_FIELD(temp_r31, s16 *, 0x226) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0xC);
        M2C_FIELD(temp_r31, s16 *, 0x228) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0xE);
        M2C_FIELD(temp_r31, s16 *, 0x22A) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x10);
        M2C_FIELD(temp_r31, s16 *, 0x22C) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x12);
        M2C_FIELD(temp_r31, s16 *, 0x22E) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x14);
        M2C_FIELD(temp_r31, s16 *, 0x230) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x16);
        M2C_FIELD(temp_r31, s16 *, 0x232) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x18);
        M2C_FIELD(temp_r31, s16 *, 0x234) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x1A);
        M2C_FIELD(temp_r31, s16 *, 0x236) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x1C);
        M2C_FIELD(temp_r31, s16 *, 0x238) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x1E);
        var_ctr = 0x11 - 0x10;
        if (0x10 < 0x11) {
            do {
                temp_r0 = *var_r7;
                var_r7 += 2;
                M2C_FIELD(var_r8, s16 *, 0x21A) = temp_r0;
                var_r8 += 2;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        M2C_FIELD(temp_r31, u8 *, 0xE7) = (u8) M2C_FIELD(&lbl_802BF8B8, u8 *, 0x22);
        M2C_FIELD(temp_r31, u8 *, 0xE8) = (u8) M2C_FIELD(&lbl_802BF8B8, u8 *, 0x23);
        M2C_FIELD(temp_r31, u8 *, 0xE9) = (u8) M2C_FIELD(&lbl_802BF8B8, u8 *, 0x24);
        fn_80084D5C((void *) temp_r31, 3, 0);
    }
    return temp_r31;
}
