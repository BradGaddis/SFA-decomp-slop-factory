#include "types.h"

extern void __ARQInterruptServiceRoutine();
extern u32 lbl_80385860;
extern s32 lbl_80386758;
extern s32 lbl_80386760;
extern s32 lbl_80386768;
extern s32 lbl_8038676C;
extern s32 lbl_80386770;
extern s32 lbl_80386774;
extern s32 lbl_80386778;
extern s32 lbl_8038677C;

void ARQInit(void) {
    if ((s32) lbl_8038677C != 1) {
        OSRegisterVersion(lbl_80385860);
        lbl_80386760 = 0;
        lbl_80386758 = 0;
        lbl_80386778 = 0x1000;
        fn_80143FE4((u32) &__ARQInterruptServiceRoutine);
        lbl_80386768 = 0;
        lbl_8038676C = 0;
        lbl_80386770 = 0;
        lbl_80386774 = 0;
        lbl_8038677C = 1;
    }
}
