#include "types.h"
extern u32 fn_801430A4();

u32 fn_80142DBC(u32);                               /* extern */
u32 fn_80142F30(u32);                               /* extern */
extern s32 __PADSpec;
extern u32 lbl_80385840;
extern u32 (*lbl_80385844)(u32);

u32 fn_80142D5C(u32 arg0) {
    __PADSpec = 0;
    if ((s32) arg0 == 1) {
        goto block_7;
    }
    if ((s32) arg0 >= 1) {
        goto block_4;
    }
    if ((s32) arg0 >= 0) {
        goto block_6;
    }
    goto block_9;
block_4:
    if ((s32) arg0 >= 6) {
        goto block_9;
    }
    goto block_8;
block_6:
    lbl_80385844 = fn_80142DBC;
    goto block_9;
block_7:
    lbl_80385844 = fn_80142F30;
    goto block_9;
block_8:
    lbl_80385844 = fn_801430A4;
block_9:
    lbl_80385840 = arg0;
    return arg0;
}
