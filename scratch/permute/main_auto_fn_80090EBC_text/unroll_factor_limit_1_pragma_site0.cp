#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_8022CD48;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern "C" const f32 lbl_80385AF8;
extern "C" u32 lbl_80385F2C;
extern "C" f32 lbl_80388604;

extern "C" u32 fn_80090EBC(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    M2C_UNK *var_r4;
    s32 var_ctr;
    s32 var_r6;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    void *__restrict temp_r4_7;
    void *__restrict temp_r5;

    var_r4 = &lbl_802C07B0;
    var_r6 = 0;
    var_ctr = 0x10;
loop_1:
    if ((s32) arg0 == (s32) M2C_FIELD(var_r4, s32 *, 0x68)) {

    } else {
        var_r6 += 1;
        temp_r4 = (unsigned char *)(var_r4 + 0x74);
        if ((s32) arg0 == (s32) M2C_FIELD(var_r4, s32 *, 0xDC)) {

        } else {
            var_r6 += 1;
            temp_r4_2 = temp_r4 + 0x74;
            if ((s32) arg0 == (s32) M2C_FIELD(temp_r4, s32 *, 0xDC)) {

            } else {
                var_r6 += 1;
                temp_r4_3 = temp_r4_2 + 0x74;
                if ((s32) arg0 == (s32) M2C_FIELD(temp_r4_2, s32 *, 0xDC)) {

                } else {
                    var_r6 += 1;
                    temp_r4_4 = temp_r4_3 + 0x74;
                    if ((s32) arg0 == (s32) M2C_FIELD(temp_r4_3, s32 *, 0xDC)) {

                    } else {
                        var_r6 += 1;
                        temp_r4_5 = temp_r4_4 + 0x74;
                        if ((s32) arg0 == (s32) M2C_FIELD(temp_r4_4, s32 *, 0xDC)) {

                        } else {
                            var_r6 += 1;
                            temp_r4_6 = temp_r4_5 + 0x74;
                            if ((s32) arg0 == (s32) M2C_FIELD(temp_r4_5, s32 *, 0xDC)) {

                            } else {
                                var_r6 += 1;
                                if ((s32) arg0 == (s32) M2C_FIELD(temp_r4_6, s32 *, 0xDC)) {

                                } else {
                                    var_r4 = (int *)(temp_r4_6 + 0x74 + 0x74);
                                    var_r6 += 1;
                                    var_ctr -= 1;
                                    if (var_ctr == 0) {
                                        var_r6 = -1;
                                    } else {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (((u32) lbl_80385F2C == 0U) || (var_r6 < 0) || (var_r6 >= 0x80)) {
        return -1U;
    }
    temp_r5 = (u8 *)&lbl_802C07B0 + (var_r6 * 0x74);
    temp_r4_7 = (u8 *)&lbl_8022CD48 + (M2C_FIELD(temp_r5, s16 *, 0x30) * 0x18);
    M2C_FIELD(temp_r5, s16 *, 0x32) = (s16) (M2C_FIELD(temp_r4_7, f32 *, 0x14) + ((lbl_80385AF8 * (M2C_FIELD(temp_r4_7, f32 *, 0x10) * farg0)) / lbl_80388604));
    return (u32) var_r6;
}
