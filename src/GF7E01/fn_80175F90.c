#include "types.h"

extern u8 *lbl_803869E0;
extern u16 lbl_803869B0;
extern u32 lbl_803869C4;
extern u32 lbl_803869AC;
__declspec(section ".data") extern u8 lbl_802FB080[];

extern void fn_80158A3C(u32);
extern void fn_801587BC(u32, u32, u32, u32);
extern void fn_8015902C(u32, u32);

void fn_80175F90(s32 arg0) {
    fn_80158A3C(2);
    fn_801587BC(0, 2, *(u16 *) (lbl_803869E0 + 4), lbl_803869B0);
    if (arg0 != 0) {
        fn_8015902C(lbl_803869C4 + lbl_803869AC, 1);
    }
    fn_8015902C(lbl_803869C4 + lbl_803869AC, 1);
    fn_80158A3C(3);
    fn_801587BC(0, 0, *(u16 *) (lbl_803869E0 + 4), 2);
    if (arg0 != 0) {
        fn_8015902C((u32) lbl_802FB080, 1);
    }
    fn_8015902C((u32) lbl_802FB080, 1);
    fn_801587BC(0, 0, *(u16 *) (lbl_803869E0 + 4), *(u16 *) (lbl_803869E0 + 6));
}
