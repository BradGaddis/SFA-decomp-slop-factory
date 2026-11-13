#include "types.h"

extern M2C_UNK *lbl_802FA458;
__declspec(section ".data") extern M2C_UNK lbl_802FA5EC;
extern u32 lbl_80386958;
extern u32 lbl_8038695C;
extern u32 lbl_80386960;
extern s32 lbl_80386964;

u32 fn_80169184(u32 arg0) {
    u16 s0;
    s32 temp_ctr;
    s32 temp_r31;
    u32 temp_r3;
    u32 phi_r4;
    u8 *phi_r6;
    M2C_UNK **phi_r4_2;
    s32 phi_ctr;

    if ((u32) lbl_8038695C != 0) {
        fn_8016925C();
    }
    temp_r31 = arg0 * 0x10;
    temp_r3 = fn_8015FFD4(temp_r31);
    lbl_8038695C = temp_r3;
    if (temp_r3 == 0) {
        return 0U;
    }
    fn_80160428((void *) temp_r3, temp_r31);
    lbl_80386964 = 0;
    lbl_80386960 = arg0;
    lbl_80386958 = lbl_8038695C;
    phi_r4 = 0U;
    phi_r6 = (void *) lbl_8038695C;
loop_6:
    if (phi_r4 < (u32) (lbl_80386960 - 1)) {
        M2C_FIELD(phi_r6, s32 *, 4) = (s32) (phi_r6 + 0x10);
        phi_r4 += 1;
        phi_r6 += 0x10;
        goto loop_6;
    }
    M2C_FIELD(phi_r6, s32 *, 4) = 0;
    phi_r4_2 = &lbl_802FA458;
    phi_ctr = 0x65;
    do {
        *phi_r4_2 = &lbl_802FA5EC;
        temp_ctr = phi_ctr - 1;
        phi_r4_2 += 4;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    return 1U;
}