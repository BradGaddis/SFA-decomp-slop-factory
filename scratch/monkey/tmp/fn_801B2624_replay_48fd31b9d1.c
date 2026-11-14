#include "types.h"
extern u32 m2c_untyped_call();
extern u32 fn_80197E2C();
extern u32 fn_80197E2C();
extern u32 fn_80197E50();
extern u32 fn_80197EC4();

__declspec(section ".data") extern M2C_UNK lbl_8021A038;
__declspec(section ".data") extern u8 lbl_8021A08C;
extern M2C_UNK *lbl_8036A4E4;
__declspec(section ".data") extern u32 lbl_8036A4E8;

u32 fn_801B2624(u32 arg0, u32 arg1) {
    s32 *var_r4;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_r5;
    u32 var_ctr;
    u8 *temp_r4;
    u8 *var_r7;

    lbl_8036A4E4 = &lbl_8021A038;
    if ((u8) lbl_8021A08C != 1) {
loop_1:
        m2c_untyped_call();
        goto loop_1;
    }
    lbl_8036A4E8 = arg1;
    fn_801DF584(arg1, 0U, (u32) (((arg0 - 1) << 8) + 0x110) >> 2U, (u32) &lbl_8036A4E8);
    var_r5 = 0;
    M2C_FIELD(lbl_8036A4E8, s32 *, 0) = 0;
    M2C_FIELD(lbl_8036A4E8, s32 *, 4) = 0;
    M2C_FIELD(lbl_8036A4E8, s32 *, 8) = 0;
    M2C_FIELD(lbl_8036A4E8, u32 *, 0xC) = arg0;
    temp_r4 = (unsigned char *) (lbl_8036A4E8 + 0x10);
    if ((s32) arg0 > 0) {
        temp_r6 = arg0 - 8;
        if ((s32) arg0 > 8) {
            var_r7 = temp_r4;
            var_ctr = (u32) (temp_r6 + 7) >> 3U;
            if (temp_r6 > 0) {
                do {
                    M2C_FIELD(var_r7, s32 *, 0) = 1;
                    var_r5 += 8;
                    M2C_FIELD(var_r7, s32 *, 0x100) = 1;
                    M2C_FIELD(var_r7, s32 *, 0x200) = 1;
                    M2C_FIELD(var_r7, s32 *, 0x300) = 1;
                    M2C_FIELD(var_r7, s32 *, 0x400) = 1;
                    M2C_FIELD(var_r7, s32 *, 0x500) = 1;
                    M2C_FIELD(var_r7, s32 *, 0x600) = 1;
                    M2C_FIELD(var_r7, s32 *, 0x700) = 1;
                    var_r7 += 0x800;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
        var_r4 = (int *) (temp_r4 + (var_r5 << 8));
        var_ctr_2 = arg0 - var_r5;
        if (var_r5 < (s32) arg0) {
            do {
                *var_r4 = 1;
                var_r4 += 0x100;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    fn_801B1F04();
    fn_801B21B4();
    return 0U;
}
