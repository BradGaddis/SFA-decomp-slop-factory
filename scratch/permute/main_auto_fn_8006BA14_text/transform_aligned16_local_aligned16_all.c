#include "types.h"

extern u32 lbl_80385DCC;
extern void *lbl_80385DD0;
extern f32 lbl_80385DD4;
extern const f32 lbl_80385DD8;
extern f32 lbl_80387DE8;

void fn_8006BA14(u32 arg0, u32 arg1) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    f32 __attribute__((aligned(16))) temp_f2;
    f32 __attribute__((aligned(16))) var_f31;
    u8 *temp_r31;

    if ((s32) arg0 != 2) {
        if ((s32) arg0 < 2) {

        }
    } else {
        temp_r31 = (unsigned char *) (M2C_FIELD(lbl_80385DD0, s32 *, 4) + (arg1 * 0x18));
        temp_f2 = M2C_FIELD(temp_r31, f32 *, 8);
        var_f31 = lbl_80385DD4 * temp_f2;
        if (temp_f2 > lbl_80387DE8) {
            var_f31 += lbl_80385DD8;
        }
        switch (arg1) {
        case 0:
        case 9:
        case 11:
        case 13:
        case 14:
        case 16:
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            arg_sp10 = 0;
            arg_sp10 = -0x8000;
            arg_sp14 = 0;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
            return;
        case 12:
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            arg_sp10 = 0;
            arg_sp10 = 0x4000;
            arg_sp14 = 0;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
            arg_sp10 = -0x8000;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
            arg_sp10 = -0x4000;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
            return;
        case 18:
            fn_80162610(1);
            fn_80075048(var_f31, M2C_FIELD(temp_r31, f32 *, 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            /* fallthrough */
        default:
            return;
        }
    }
}
