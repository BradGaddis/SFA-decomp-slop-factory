#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001CCE0(void *);

__declspec(section ".data") extern M2C_UNK lbl_80200B40;
extern "C" void fn_801FA8E4(void *, void *);
extern "C" s32 strncmp(const void *, const void *, u32);
__declspec(section ".data") extern M2C_UNK lbl_8021D06C;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
extern "C" const M2C_UNK lbl_80386C78;
extern "C" const M2C_UNK lbl_80386C80;
extern "C" const M2C_UNK lbl_80386C88;
extern "C" const M2C_UNK lbl_80386C90;
extern "C" const M2C_UNK lbl_80386C98;
extern "C" M2C_UNK lbl_80386C9C;

extern "C" void fn_80011798(void) {
    u8 temp_r3;
    s32 var_ctr;
    u8 temp_r0;
    void *temp_r28;
    u8 *temp_r6;
    u8 *var_r30;
    u8 *var_r6;
    s32 var_r29;
    u8 temp_r0_2;
    u8 temp_r3_2;

    u8 *b = (u8 *) &lbl_80200B40;
    fn_8001CCE0( (void *)(M2C_UNK)(NULL) );
    var_r29 = 0;
    var_r30 = (u8 *)(&lbl_8029E460);
    do {
        temp_r28 = var_r30 + 0xDC;
        if (strncmp((const void *)(temp_r28),b + 0x84,0x10) == 0) {
            fn_801FA8E4((void *)(temp_r28),(void *)((void *) &lbl_80386C78));
        } else if (strncmp((const void *)(temp_r28),b + 0x94,0x10) == 0) {
            fn_801FA8E4((void *)(temp_r28),(void *)((void *) &lbl_80386C80));
        } else if (strncmp((const void *)(temp_r28),b + 0xA4,0x10) == 0) {
            fn_801FA8E4((void *)(temp_r28),(void *)((void *) &lbl_80386C88));
        } else if (strncmp((const void *)(temp_r28),(const void *)(&lbl_80386C90),0x10) == 0) {
            fn_801FA8E4((void *)(temp_r28),(void *)((void *) &lbl_80386C98));
        } else if (strncmp((const void *)(temp_r28),b + 0xB0,0x10) == 0) {
            fn_801FA8E4((void *)(temp_r28),(void *)((void *) &lbl_80386C9C));
        }
        var_r29 += 1;
        var_r30 += 0x1B4;
    } while (var_r29 < 0x14);
    var_r6 = (u8 *)(&lbl_8021D06C);
    var_ctr = 8;
    do {
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3 = M2C_FIELD(var_r6, u8 *, 0);
            if (temp_r3 & 4) {
                M2C_FIELD(var_r6, u8 *, 0) = (u8) (temp_r3 | 8);
            }
            temp_r0 = M2C_FIELD(var_r6, u8 *, 0);
            M2C_FIELD(var_r6, u8 *, 1) = temp_r0;
            M2C_FIELD(var_r6, u8 *, 2) = temp_r0;
            if (M2C_FIELD(var_r6, u8 *, 2) & 8) {
                M2C_FIELD(var_r6, u8 *, 4) = (u8) (M2C_FIELD(var_r6, u8 *, 4) & 0xFFFFFFFB);
            }
        }
        temp_r6 = (unsigned char *) (var_r6 + 7);
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3_2 = M2C_FIELD(var_r6, u8 *, 7);
            if (temp_r3_2 & 4) {
                M2C_FIELD(var_r6, u8 *, 7) = (u8) (temp_r3_2 | 8);
            }
            temp_r0_2 = M2C_FIELD(var_r6, u8 *, 7);
            M2C_FIELD(temp_r6, u8 *, 1) = temp_r0_2;
            M2C_FIELD(temp_r6, u8 *, 2) = temp_r0_2;
            if (M2C_FIELD(temp_r6, u8 *, 2) & 8) {
                M2C_FIELD(temp_r6, u8 *, 4) = (u8) (M2C_FIELD(temp_r6, u8 *, 4) & 0xFFFFFFFB);
            }
        }
        var_r6 = (u8 *)((int *) (temp_r6 + 7));
        var_ctr -= 1;
    } while (var_ctr != 0);
}
