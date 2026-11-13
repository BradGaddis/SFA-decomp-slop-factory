#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK memset(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
__declspec(section ".data") extern M2C_UNK lbl_802A2E40;
__declspec(section ".data") extern M2C_UNK lbl_802A6580;

extern "C" void fn_800219F8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    M2C_UNK *var_r6;
    s32 temp_r31;
    s32 temp_r6;
    s32 var_ctr;
    u8 temp_r7;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r6_2;
    temp_r6_3 * u8;

    temp_r6 = (s32) (-(s32) M2C_FIELD(&lbl_802A2E40, u8 *, 7) | M2C_FIELD(&lbl_802A2E40, u8 *, 7)) >> 0x1F;
    temp_r31 = 2 & temp_r6;
    memset(&lbl_802A6580, 0, 0x1E, temp_r6, M2C_FIELD(&lbl_802A2E40, u8 *, 7));
    var_r6 = &lbl_8029E460;
    var_r5 = &lbl_80223B40;
    var_r4 = &lbl_802A6580;
    var_ctr = 0xA;
    do {
        temp_r7 = M2C_FIELD(var_r5, u8 *, 2);
        if (temp_r7 & 1) {
            M2C_FIELD(var_r4, s8 *, 0) = 1;
        } else if ((temp_r31 & temp_r7) && ((s8) M2C_FIELD(var_r6, u8 *, 0x8C) != 0)) {
            M2C_FIELD(var_r4, s8 *, 0) = 1;
        }
        temp_r7_2 = M2C_FIELD(var_r5, u8 *, 0x10);
        temp_r4 = (unsigned char *) (var_r4 + 1);
        temp_r5 = (unsigned char *) (var_r5 + 0xE);
        temp_r6_2 = (unsigned char *) (var_r6 + 1);
        if (temp_r7_2 & 1) {
            M2C_FIELD(var_r4, s8 *, 1) = 1;
        } else if ((temp_r31 & temp_r7_2) && ((s8) M2C_FIELD(temp_r6_2, u8 *, 0x8C) != 0)) {
            M2C_FIELD(var_r4, s8 *, 1) = 1;
        }
        temp_r7_3 = M2C_FIELD(temp_r5, u8 *, 0x10);
        temp_r6_3 = temp_r6_2 + 1;
        if (temp_r7_3 & 1) {
            M2C_FIELD(temp_r4, s8 *, 1) = 1;
        } else if ((temp_r31 & temp_r7_3) && ((s8) M2C_FIELD(temp_r6_3, u8 *, 0x8C) != 0)) {
            M2C_FIELD(temp_r4, s8 *, 1) = 1;
        }
        var_r5 = (int *) (temp_r5 + 0xE + 0xE);
        var_r4 = (int *) (temp_r4 + 1 + 1);
        var_r6 = (int *) (temp_r6_3 + 1);
        var_ctr -= 1;
    } while (var_ctr != 0);
}
