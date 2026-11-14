#include "types.h"

M2C_UNK memcpy(s32, s32, u32);                      /* extern */
M2C_UNK memset(s32, M2C_UNK, s32);                  /* extern */

u32 fn_801A0134(u32 arg0) {
    u16 __attribute__((aligned(16))) s0;
    s32 sp14;
    u32 sp10;
    s32 sp8;
    s16 temp_r6_3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r19;
    s32 var_r19_2;
    s32 var_r19_3;
    s32 var_r20;
    s32 var_r25_2;
    u32 *var_r21_2;
    u32 *var_r22;
    u32 temp_r3_4;
    u32 var_r21_3;
    u32 var_r22_2;
    u32 var_r23_2;
    u32 var_r25;
    u32 var_r31;
    void ***temp_r24;
    void ***var_r21;
    void ***var_r23;
    void **temp_r30;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;

    u8 *spC;
    var_r31 = 0;
    temp_r24 = (void ***) (arg0 + 4);
    temp_r30 = M2C_FIELD(arg0, void ***, 0xC);
loop_1:
    temp_r5 = *temp_r30;
    if (((s32) (M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r30, 0, temp_r5) / 18) / (s32) M2C_FIELD(arg0, s32 *, 0x58)) > 0) {
  var_r20 = M2C_FIELD(arg0, s32 *, 0x3C) - M2C_FIELD(arg0, s32 *, 0x30);
         temp_r4 = M2C_FIELD(arg0, s32 *, 0x44);
        sp10 = arg0 + 0x90;
        sp14 = arg0 + 0xD0;
        if (temp_r4 < var_r20) {
            var_r20 = temp_r4;
        }
        var_r25 = 0;
        var_r21 = temp_r24;
        var_r19 = 0;
loop_8:
        if (var_r19 >= (s32) M2C_FIELD(arg0, s32 *, 0x58)) {
            var_r23 = temp_r24;
            var_r22 = &sp10;
            var_r19_2 = 0;
loop_14:
            if (var_r19_2 < (s32) M2C_FIELD(arg0, s32 *, 0x58)) {
                var_r25 = 0;
loop_12:
                if ((s32) var_r25 < var_r20) {
                    temp_r3 = *var_r23;
                    temp_r7 = *temp_r3;
                    M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, s32, s32 *, void *), 0x18)(temp_r3, 1, var_r20 * 2, &sp8, temp_r7);
                    memcpy(*var_r22 + ((unsigned int) var_r25 * 2), sp8, (unsigned int) spC);
                    temp_r3_2 = *var_r23;
                    temp_r6 = *temp_r3_2;
                    var_r25 += (s16) ((u32) spC >> 1U);
                    M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r3_2, 0, &sp8, temp_r6);
                    goto loop_12;
                }
                var_r23 += 4;
                var_r22 += 4;
                var_r19_2 += 1;
                goto loop_14;
            }
        } else {
            temp_r3_3 = *var_r21;
            temp_r5_2 = *temp_r3_3;
            var_r25 = M2C_FIELD(temp_r5_2, u32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3_3, 1, temp_r5_2) >> 1U;
            if ((s32) var_r25 < var_r20) {
                var_r25 = 0;
            } else {
                var_r21 += 4;
                var_r19 += 1;
                goto loop_8;
            }
        }
        if ((s32) var_r25 == 0) {
            var_r0 = 0;
        } else {
            if (var_r20 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
                var_r21_2 = &sp10;
                var_r19_3 = 0;
loop_22:
                if (var_r19_3 < (s32) M2C_FIELD(arg0, s32 *, 0x58)) {
                    temp_r3_4 = *var_r21_2;
                    if (temp_r3_4 != 0U) {
                        memset(temp_r3_4 + (var_r20 * 2), 0, (M2C_FIELD(arg0, s32 *, 0x44) - var_r20) * 2);
                    }
                    var_r21_2 += 4;
                    var_r19_3 += 1;
                    goto loop_22;
                }
            }
            var_r21_3 = arg0;
            var_r22_2 = arg0;
            var_r23_2 = arg0;
            var_r25_2 = 0;
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + M2C_FIELD(arg0, s32 *, 0x44));
loop_25:
            if (var_r25_2 < (s32) M2C_FIELD(arg0, s32 *, 0x58)) {
                fn_801A0844(arg0, (u32) var_r25_2);
                temp_r6_2 = M2C_FIELD(var_r21_3, void **, 0x80);
                temp_r5_3 = M2C_FIELD(temp_r6_2, void **, 0x88);
                M2C_FIELD(var_r22_2, s16 *, 0x290) = (s16) M2C_FIELD(temp_r6_2, s16 *, 0x7C);
                M2C_FIELD(var_r23_2, f64 *, 0x298) = (f64) M2C_FIELD(temp_r6_2, f64 *, 0x80);
                temp_r6_3 = M2C_FIELD(temp_r5_3, s16 *, 0xA);
                M2C_FIELD(var_r22_2, s16 *, 0x88) = (s16) M2C_FIELD(temp_r5_3, s16 *, 8);
                M2C_FIELD(var_r22_2, s16 *, 0x8C) = temp_r6_3;
                fn_801A0610(arg0, (u32) var_r25_2, (u32) temp_r5_3, (u32) temp_r6_3);
                var_r21_3 += 4;
                var_r22_2 += 2;
                var_r23_2 += 8;
                var_r25_2 += 1;
                goto loop_25;
            }
            var_r0 = M2C_FIELD(arg0, s32 *, 0x44);
        }
        if (var_r0 != 0) {
            var_r31 += fn_801A03D0(arg0);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x30) < (s32) M2C_FIELD(arg0, s32 *, 0x3C)) {
                goto loop_1;
            }
        }
    }
    return var_r31;
}
