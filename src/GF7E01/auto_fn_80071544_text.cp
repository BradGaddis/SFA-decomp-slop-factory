#include "types.h"

typedef struct {
    u8 unk0[0x38];
    s16 unk38;
} Sp80071544;

extern "C" {

extern "C" u32 fn_80068904(u32);
extern "C" void fn_8001A598(u32, Sp80071544 *, u32, u32);

__declspec(section ".data") extern M2C_UNK lbl_802BD11C;
__declspec(section ".data") extern s16 lbl_802BD134;
extern s32 lbl_80385DCC;
extern s32 lbl_80385DD0;
extern s32 lbl_80385E48;
extern s32 lbl_80385E4C;
extern s32 lbl_80385E5C;
extern s32 lbl_80385E60;

s32 fn_80071544(u32 arg0, u32 arg4, u32 arg2, u32 arg3) {
    Sp80071544 sp;
    s32 var_r3;

    fn_8001A598(arg0, &sp, arg2, arg3);
    if (sp.unk38 == 3) {
        lbl_80385DCC = lbl_802BD134;
        lbl_80385DD0 = lbl_80385E48;
        fn_80068904(((u32 *) &lbl_802BD11C)[lbl_80385E4C]);
        var_r3 = 0;
        lbl_80385E4C += 1;
    } else {
        var_r3 = -1;
        lbl_80385E5C |= 0x40;
    }
    lbl_80385E60 = 0;
    return var_r3;
}

}
