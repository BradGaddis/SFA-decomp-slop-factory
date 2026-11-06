#include "types.h"

extern s32 DVDGetDriveStatus(void);
extern s32 fn_80177900(s32, s32);
extern void fn_8009FB2C(void);
extern void fn_80126458(void);
extern s16 lbl_80385FF0;
extern u8 lbl_802A2B60[];
extern u8 lbl_80385FE8;

void fn_8009FA68(void) {
    s32 temp_r3;

    temp_r3 = DVDGetDriveStatus();
    if ((temp_r3 != 0) && (temp_r3 != 1)) {
        fn_8009FB2C();
        if ((s8) lbl_80385FE8 == 0) {
            lbl_80385FE8 = 1;
            lbl_80385FF0 = M2C_FIELD(lbl_802A2B60, u16 *, 0x148);
        }
        M2C_FIELD(lbl_802A2B60, u16 *, 0x148) = (u16) (M2C_FIELD(lbl_802A2B60, u16 *, 0x148) | 0x101);
        fn_80177900(3, 0);
        fn_80126458();
        return;
    }
    if ((s8) lbl_80385FE8 != 0) {
        lbl_80385FE8 = 0;
        M2C_FIELD(lbl_802A2B60, u16 *, 0x148) = (u16) (s16) lbl_80385FF0;
        if (!(lbl_80385FF0 & 1)) {
            fn_80177900(3, 1);
        }
    }
}
