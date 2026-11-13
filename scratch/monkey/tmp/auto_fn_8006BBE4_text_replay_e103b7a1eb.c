#include "types.h"

extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;
extern extern void();
extern const f32 lbl_80387DE8;

u32 fn_8006BBE4(u32 arg0, u32 arg1) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    u32 temp_r0;
    u32 var_r3;

    var_r3 = arg0;
    if ((s32) var_r3 == 2) {
        goto block_5;
    }
    if ((s32) var_r3 >= 2) {
        goto block_3;
    }
    return var_r3;
block_3:
    if ((s32) var_r3 >= 4) {
        goto block_13;
    }
    goto block_10;
block_5:
    temp_r0 = arg1 - 0x26;
    if (temp_r0 > 0x15U) {
        goto block_13;
    }
    var_r3 = (u32) &jumptable_8022A708;
    switch (*((u32) (u8 *)&jumptable_8022A708 + (temp_r0 * 4))); /* unable to parse jump table */
case 7:
case 9:
case 10:
case 11:
case 19:
case 20:
case 21:
    fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
    arg_sp10 = 0;
    arg_sp10 = -0x8000;
    arg_sp14 = 0;
    fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
    return fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
case 0:
    arg_sp10 = 0;
    arg_sp10 = (s16) ((s32) lbl_80385DE4 >> 4);
    arg_sp14 = 0;
    fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
    return fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
case 1:
    arg_sp10 = 0;
    arg_sp14 = 0;
    arg_sp10 = (s16) ((s32) -lbl_80385DE4 >> 4);
    fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
    return fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
block_10:
    if ((s32) arg1 == 0x4C) {
        goto block_12;
    }
    return var_r3;
block_12:
    lbl_80385E40 = fn_8006DA6C;
    var_r3 = fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8, M2C_ERROR(/* Read from unset register $f2 */));
case 2:
case 3:
case 4:
case 5:
case 6:
case 8:
case 12:
case 13:
case 14:
case 15:
case 16:
case 17:
case 18:
block_13:
    return var_r3;
}