#include "types.h"

extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;

extern const f32 lbl_80387DE8;

    extern M2C_UNK __attribute__((aligned(16))) lbl_80385E40;
    extern M2C_UNK __attribute__((aligned(16))) fn_8006DA6C;
void fn_8006BBE4(u32 arg0, u32 arg1) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 2:                                         /* switch 1 */
        switch (arg1) {                             /* switch 2 */
        case 0x2D:                                  /* switch 2 */
        case 0x2F:                                  /* switch 2 */
        case 0x30:                                  /* switch 2 */
        case 0x31:                                  /* switch 2 */
        case 0x39:                                  /* switch 2 */
        case 0x3A:                                  /* switch 2 */
        case 0x3B:                                  /* switch 2 */
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            arg_sp10 = 0;
            arg_sp10 = -0x8000;
            arg_sp14 = 0;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
            return;
        case 0x26:                                  /* switch 2 */
            arg_sp10 = 0;
            arg_sp10 = (s16) ((s32) lbl_80385DE4 >> 4);
            arg_sp14 = 0;
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
            return;
        case 0x27:                                  /* switch 2 */
            arg_sp10 = 0;
            arg_sp14 = 0;
            arg_sp10 = (s16) ((s32) -lbl_80385DE4 >> 4);
            fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp20, lbl_80387DE8);
            return;
        default:                                    /* switch 2 */
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        if ((s32) arg1 != 0x4C) {
            return;
        }
        lbl_80385E40 = fn_8006DA6C;
        fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
        break;
    }
}
