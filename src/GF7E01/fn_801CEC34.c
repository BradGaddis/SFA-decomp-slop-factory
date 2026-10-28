#include "types.h"

void fn_801AA4A8(void);
void fn_801CDC94(void *);
void fn_801CE9B8(void);
void fn_801DB124(void *);
u32 fn_801D71A0(u32);
u32 fn_801DB6B8(u32);
__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

u32 fn_801CEC34(void) {
    u8 *var_r31;
    u32 var_r30;
    u32 temp_r31;
    s32 var_r29;
    u32 temp_r3;
    u32 var_r3;

    var_r31 = (u8 *)&lbl_8036C3E8 + 0x204;
    var_r30 = 0;
    var_r29 = 0;
    do {
        temp_r3 = M2C_FIELD(var_r31, u32 *, 0);
        if (temp_r3 != 0) {
            var_r30 = fn_801D71A0(temp_r3);
        }
        var_r29 += 1;
        var_r31 += 4;
    } while (var_r29 < 8);
    fn_801DB124((u8 *)&lbl_8036C3E8 + 0x1B0);
    fn_801CDC94((u8 *)&lbl_8036C3E8 + 0x1BC);
    temp_r31 = fn_801DB6B8((u32) ((u8 *)&lbl_8036C3E8 + 0x1C0));
    fn_801CE9B8();
    fn_801AA4A8();
    if ((s32) temp_r31 != 0) {
        return temp_r31;
    }
    var_r3 = 0;
    if ((s32) var_r30 != 0) {
        var_r3 = var_r30;
    }
    return var_r3;
}
