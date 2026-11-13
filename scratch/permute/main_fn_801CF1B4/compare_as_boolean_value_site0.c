#include "types.h"
extern u32 fn_801CF194();
extern u32 saved_reg_lr;

void *__restrict fn_801B2250(M2C_UNK);                         /* extern */

u32 fn_801CF1B4(u32 arg0) {
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r6;
    u8 *temp_r31;
    void *__restrict temp_r3;
    u8 *var_r4;
    u8 *var_r7;
    u32 b0;

    var_r6 = 0;
    temp_r31 = (unsigned char *)(arg0 + 0x2190);
    M2C_FIELD(arg0, void **, 0x1F74) = temp_r31;
    var_r7 = temp_r31;
    M2C_FIELD(arg0, void **, 0x2190) = NULL;
    M2C_FIELD(arg0, s32 *, 0x2194) = 0;
    M2C_FIELD(arg0, s32 *, 0x2198) = 0;
    M2C_FIELD(arg0, s32 *, 0x21A4) = -1;
    M2C_FIELD(arg0, s32 *, 0x21A0) = 0x7FFFFFFF;
    M2C_FIELD(arg0, s32 *, 0x21AC) = -1;
    M2C_FIELD(arg0, s32 *, 0x21A8) = 0x7FFFFFFF;
    M2C_FIELD(arg0, s32 *, 0x21B0) = 0;
    M2C_FIELD(arg0, s32 *, 0x21B4) = 0x7FFFFFFF;
    M2C_FIELD(arg0, s32 *, 0x21B8) = 0x7FFFFFFF;
    M2C_FIELD(arg0, s32 *, 0x21BC) = -1;
    M2C_FIELD(arg0, s32 *, 0x21C0) = -1;
    M2C_FIELD(arg0, s32 *, 0x21C4) = -1;
    M2C_FIELD(arg0, s32 *, 0x21C8) = -1;
    M2C_FIELD(arg0, s32 *, 0x21CC) = 0;
    var_ctr = 2;
    do {
        M2C_FIELD(var_r7, s32 *, 0x40) = 0;
        var_r6 += 0x20;
        M2C_FIELD(var_r7, s32 *, 0x44) = 0;
        M2C_FIELD(var_r7, s32 *, 0x48) = 0;
        M2C_FIELD(var_r7, s32 *, 0x4C) = 0;
        M2C_FIELD(var_r7, s32 *, 0x50) = 0;
        M2C_FIELD(var_r7, s32 *, 0x54) = 0;
        M2C_FIELD(var_r7, s32 *, 0x58) = 0;
        M2C_FIELD(var_r7, s32 *, 0x5C) = 0;
        M2C_FIELD(var_r7, s32 *, 0x60) = 0;
        M2C_FIELD(var_r7, s32 *, 0x64) = 0;
        M2C_FIELD(var_r7, s32 *, 0x68) = 0;
        M2C_FIELD(var_r7, s32 *, 0x6C) = 0;
        M2C_FIELD(var_r7, s32 *, 0x70) = 0;
        M2C_FIELD(var_r7, s32 *, 0x74) = 0;
        M2C_FIELD(var_r7, s32 *, 0x78) = 0;
        M2C_FIELD(var_r7, s32 *, 0x7C) = 0;
        M2C_FIELD(var_r7, s32 *, 0x80) = 0;
        M2C_FIELD(var_r7, s32 *, 0x84) = 0;
        M2C_FIELD(var_r7, s32 *, 0x88) = 0;
        M2C_FIELD(var_r7, s32 *, 0x8C) = 0;
        M2C_FIELD(var_r7, s32 *, 0x90) = 0;
        M2C_FIELD(var_r7, s32 *, 0x94) = 0;
        M2C_FIELD(var_r7, s32 *, 0x98) = 0;
        M2C_FIELD(var_r7, s32 *, 0x9C) = 0;
        M2C_FIELD(var_r7, s32 *, 0xA0) = 0;
        M2C_FIELD(var_r7, s32 *, 0xA4) = 0;
        M2C_FIELD(var_r7, s32 *, 0xA8) = 0;
        M2C_FIELD(var_r7, s32 *, 0xAC) = 0;
        M2C_FIELD(var_r7, s32 *, 0xB0) = 0;
        M2C_FIELD(var_r7, s32 *, 0xB4) = 0;
        M2C_FIELD(var_r7, s32 *, 0xB8) = 0;
        M2C_FIELD(var_r7, s32 *, 0xBC) = 0;
        var_r7 += 0x80;
        var_ctr -= 1;
    } while (var_ctr != 0);
    var_r4 = temp_r31 + (var_r6 * 4);
    var_ctr_2 = 0x44 - var_r6;
    if ((var_r6 < 0x44) != 0) {
        do {
            M2C_FIELD(var_r4, s32 *, 0x40) = 0;
            var_r4 += 4;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    }
    M2C_FIELD(temp_r31, s32 *, 0x150) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x154) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x158) = -1;
    temp_r3 = fn_801B2250(0);
    if (temp_r3 == NULL) {
        return fn_801CEB3C(0, -0xFFF2F8);
    }
    if (fn_801B2400(temp_r3, (s32) fn_801CF194, (s32) arg0) != 0) {
        fn_801B21B8((u32) temp_r3);
        return fn_801CEB3C(0, -0xFFF2F7);
    }
    M2C_FIELD(arg0, void **, 0x2190) = temp_r3;
    return 0U;
}
