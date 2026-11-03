#include "types.h"

extern void stateTimeout();
extern void fn_8013F8A8();
extern void stateReady_8013DA90();
extern u8 DummyCommandBlock_802DE6C0[];
extern s32 FatalErrorFlag_80386610;
extern u32 executing_803865F8;
extern u32 lbl_80386618;
extern M2C_UNK (*lbl_8038661C)(M2C_UNK, M2C_UNK *);

void cbForStateError_8013CCC0(u32 arg0) {
    M2C_UNK (**temp_pp)(M2C_UNK, M2C_UNK *);
    M2C_UNK *temp_r31;

    M2C_FIELD(executing_803865F8, s32 *, 0xC) = -1;
    if (arg0 == 0x10U) {
        stateTimeout();
        return;
    }
    fn_8013F8A8();
    temp_r31 = (M2C_UNK *) executing_803865F8;
    FatalErrorFlag_80386610 = 1;
    executing_803865F8 = (u32) DummyCommandBlock_802DE6C0;
    temp_pp = (M2C_UNK (**)(M2C_UNK, M2C_UNK *)) ((u8 *) temp_r31 + 0x28);
    if (*temp_pp != NULL) {
        (*temp_pp)(-1, temp_r31);
    }
    if (lbl_80386618 != 0U) {
        lbl_80386618 = 0U;
        if (lbl_8038661C != NULL) {
            lbl_8038661C(0, temp_r31);
        }
    }
    stateReady_8013DA90();
}
