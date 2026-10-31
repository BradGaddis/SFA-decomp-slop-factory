#include "types.h"

extern M2C_UNK fn_80145B98();
extern void *lbl_80386758;
extern void *lbl_80386768;
extern s32 lbl_8038676C;
extern M2C_UNK (*lbl_80386770)(void *);
extern M2C_UNK (*lbl_80386774)(s32);

void __ARQInterruptServiceRoutine(void) {
    if (lbl_80386770 != NULL) {
        lbl_80386770(lbl_80386768);
        lbl_80386768 = NULL;
        lbl_80386770 = NULL;
    } else if (lbl_80386774 != NULL) {
        lbl_80386774(lbl_8038676C);
        lbl_8038676C = 0;
        lbl_80386774 = NULL;
    }
    if (lbl_80386758 != NULL) {
        if (M2C_FIELD(lbl_80386758, u32 *, 8) == 0) {
            fn_80144064(M2C_FIELD(lbl_80386758, u32 *, 8), M2C_FIELD(lbl_80386758, u32 *, 0x10), M2C_FIELD(lbl_80386758, u32 *, 0x14), M2C_FIELD(lbl_80386758, u32 *, 0x18));
        } else {
            fn_80144064(M2C_FIELD(lbl_80386758, u32 *, 8), M2C_FIELD(lbl_80386758, u32 *, 0x14), M2C_FIELD(lbl_80386758, u32 *, 0x10), M2C_FIELD(lbl_80386758, u32 *, 0x18));
        }
        lbl_80386770 = M2C_FIELD(lbl_80386758, M2C_UNK (**)(void *), 0x1C);
        lbl_80386768 = lbl_80386758;
        lbl_80386758 = M2C_FIELD(lbl_80386758, void **, 0);
    }
    if (lbl_80386768 == NULL) {
        fn_80145B98();
    }
}
