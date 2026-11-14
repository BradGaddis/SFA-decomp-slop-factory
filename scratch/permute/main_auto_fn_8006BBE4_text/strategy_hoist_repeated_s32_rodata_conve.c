#include "types.h"

extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;

extern const f32 lbl_80387DE8;

    extern M2C_UNK lbl_80385E40;
    extern M2C_UNK fn_8006DA6C;

typedef struct {
    s16 a;
    s16 b;
    s16 c;
} Tri;

void fn_8006BBE4(u32 arg0, u32 arg1) {
    Tri v;
    u8 sp20[0x38] __attribute__((aligned(16)));

    switch ((s32) arg0) {                           /* switch 1; irregular */
    case 1:
        break;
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
            v.a = 0;
            v.b = -0x8000;
            v.c = 0;
            fn_80014E84((u32) &sp20[0], (u32) &v, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32)(u8 *)(void *)sp20, lbl_80387DE8);
            return;
        case 0x26:                                  /* switch 2 */
            v.a = 0;
            v.b = (s16) (a = (s32) lbl_80385DE4;   /* once, before the first call that uses it */ >> 4);
            v.c = 0;
            fn_80014E84((u32) &sp20[0], (u32) &v, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32)(u8 *)(void *)sp20, lbl_80387DE8);
            return;
        case 0x27:                                  /* switch 2 */
            v.a = 0;
            v.c = 0;
            v.b = (s16) ((s32) -lbl_80385DE4 >> 4);
            fn_80014E84((u32) &sp20[0], (u32) &v, 0U, 0U);
            fn_8007017C(lbl_80385DCC, arg1, (u32)(u8 *)(void *)sp20, lbl_80387DE8);
            return;
        default:                                    /* switch 2 */
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        switch (arg1) {
        case 0x4C:
            lbl_80385E40 = fn_8006DA6C;
            fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            break;
        }
        break;
    }
}
