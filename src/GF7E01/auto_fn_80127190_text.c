#include "types.h"

extern u8 *lbl_80386450;

void fn_80127190(void) {
    s32 var_r31;
    s32 var_r30;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    void *temp_r29;

    if ((void *) lbl_80386450 != NULL) {
        temp_r3 = M2C_FIELD(lbl_80386450, u32 *, 0x24C);
        if (temp_r3 != 0) {
            fn_80160030(temp_r3);
        }
        temp_r3_2 = M2C_FIELD(lbl_80386450, u32 *, 0x248);
        if (temp_r3_2 != 0) {
            fn_80160030(temp_r3_2);
        }
        temp_r3_3 = M2C_FIELD(lbl_80386450, u32 *, 0x240);
        if (temp_r3_3 != 0) {
            fn_80160030(temp_r3_3);
        }
        var_r30 = 0;
        var_r31 = 0;
        do {
            temp_r29 = lbl_80386450 + var_r31;
            temp_r3_4 = M2C_FIELD(temp_r29, u32 *, 4);
            if (temp_r3_4 != 0) {
                fn_80160030(temp_r3_4);
            }
            temp_r3_5 = M2C_FIELD(temp_r29, u32 *, 8);
            if (temp_r3_5 != 0) {
                fn_80160030(temp_r3_5);
            }
            var_r30 += 1;
            var_r31 += 0x18;
        } while (var_r30 < 8);
        fn_80160030((u32) lbl_80386450);
        lbl_80386450 = NULL;
    }
}
