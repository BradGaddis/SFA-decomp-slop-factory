#include "types.h"

__declspec(section ".data") extern void *lbl_80298300;

void *fn_801E6118(void *arg0) {
    s32 var_r0;
    void *(*temp_r12)();
    void *var_r3;

    var_r3 = arg0;
    if ((void *) lbl_80298300 == NULL) {
        var_r0 = 0;
    } else if ((s32) M2C_FIELD(var_r3, s32 *, 0) != 1) {
        var_r0 = 0;
    } else if ((void *) M2C_FIELD(var_r3, void **, 0x14) == NULL) {
        var_r0 = 0;
    } else {
        var_r0 = 1;
    }
    if (var_r0 == 1) {
        var_r3 = M2C_FIELD(var_r3, void **, 0x14);
        if ((void *) lbl_80298300 != NULL) {
            temp_r12 = M2C_FIELD(lbl_80298300, void *(**)(), 0x18);
            if (temp_r12 != NULL) {
                var_r3 = temp_r12();
            }
        }
    }
    return var_r3;
}
