#include "types.h"

extern u64 OSGetTime();
extern void fn_80146F7C(u32);
extern void fn_8014DE40(void *);
extern void fn_80143744(void *, u32);
extern u8 lbl_802E1D40[];
extern u8 lbl_802E6740[];
extern u32 lbl_803867DC;
extern u32 lbl_803867E0;
extern u32 lbl_803867E8;
extern u32 lbl_803867EC;
extern u32 lbl_80386808;

void fn_80147134(void) {
    if (lbl_803867E0 == 0U) {
        *(u64 *) &lbl_803867E8 = OSGetTime();
    }
    if (lbl_803867E0 == 1U) {
        lbl_803867E0 = 0U;
        fn_80146F7C(0U);
    } else {
        lbl_803867E0 = 2U;
        fn_8014DE40(lbl_802E6740);
    }
    if (lbl_80386808 == 1U) {
        fn_80143744(&lbl_802E1D40[lbl_803867DC * 0x280], 0x280U);
        lbl_803867DC += 1;
        lbl_803867DC %= 3;
    }
}
