#include "types.h"

extern s32 lbl_80386958;
extern u8 lbl_802FA458[];
extern u8 lbl_802FA5EC[];

void *fn_80169380(s32 arg0) {
    u16 s0;
    s32 temp_r5;
    s32 temp_r5_2;
    u32 **var_r6;
    u32 *temp_r5_3;
    u32 temp_r0;
    u32 temp_r0_2;

    *lbl_802FA5EC = arg0;
    temp_r5_2 = MULTU_HI(0x446F8657, arg0);
    var_r6 = (unsigned int **) (lbl_802FA458 + ((arg0 - (((u32) (((u32) (arg0 - temp_r5_2) >> 1U) + temp_r5_2) >> 6U) * 0x65)) * 4));
loop_4:
    temp_r5_3 = *var_r6;
    temp_r0 = *temp_r5_3;
    if ((u32) arg0 != temp_r0) {
        if ((u32) arg0 > temp_r0) {
            var_r6 = (unsigned int **) (temp_r5_3 + 4);
        } else {
            var_r6 = (unsigned int **) (temp_r5_3 + 8);
        }
        goto loop_4;
    }
    if ((unsigned char *) temp_r5_3 != (unsigned char *) lbl_802FA5EC) {
        return NULL;
    }
    temp_r5 = lbl_80386958;
    temp_r0_2 = M2C_FIELD(temp_r5, u32 *, 4);
    if (temp_r0_2 == 0U) {
        return NULL;
    }
    lbl_80386958 = (s32) temp_r0_2;
    M2C_FIELD(temp_r5, s32 *, 0) = arg0;
    M2C_FIELD(temp_r5, u8 **, 8) = lbl_802FA5EC;
    M2C_FIELD(temp_r5, u8 **, 4) = lbl_802FA5EC;
    *var_r6 = (u32 *) temp_r5;
    return (void *) temp_r5;
}
