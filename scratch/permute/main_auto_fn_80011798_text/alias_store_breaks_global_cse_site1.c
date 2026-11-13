#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80200B40;
__declspec(section ".data") extern M2C_UNK lbl_8021D06C;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
extern const M2C_UNK lbl_80386C78;
extern const M2C_UNK lbl_80386C80;
extern const M2C_UNK lbl_80386C88;
extern const M2C_UNK lbl_80386C90;
extern const M2C_UNK lbl_80386C98;
extern M2C_UNK lbl_80386C9C;

void fn_80011798(void) {
    s32 temp_ctr;
    s32 temp_r29;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3;
    u8 temp_r3_2;
    void *temp_r28;
    u8 *temp_r6;
    M2C_UNK *phi_r30;
    s32 phi_r29;
    s32 phi_ctr;
    M2C_UNK *phi_r6;

    fn_8001CCE0(NULL);
    phi_r30 = &lbl_8029E460;
    phi_r29 = 0;
    do {
        temp_r28 = phi_r30 + 0xDC;
        if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0x84, 0x10) == 0) {
            fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C78, ((s32)0), ((s32)0));
        } else if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0x94, 0x10) == 0) {
            fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C80, ((s32)0), ((s32)0));
        } else if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0xA4, 0x10) == 0) {
            fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C88, ((s32)0), ((s32)0));
        } else if (strncmp(temp_r28, &lbl_80386C90, 0x10) == 0) {
            fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C98, ((s32)0), ((s32)0));
        } else if (strncmp(temp_r28, (u8 *)&lbl_80200B40 + 0xB0, 0x10) == 0) {
            fn_801FA8E4((u32) temp_r28, (u32) &lbl_80386C9C, ((s32)0), ((s32)0));
        }
        temp_r29 = 1 + phi_r29;
        phi_r30 += 0x1B4;
        phi_r29 = temp_r29;
    } while (temp_r29 < 0x14);
    phi_r6 = &lbl_8021D06C;
    phi_ctr = 8;
    do {
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3 = M2C_FIELD(phi_r6, u8 *, 0);
            if (temp_r3 & 4) {
                M2C_FIELD(phi_r6, u8 *, 0) = (u8) (temp_r3 | 8);
            }
            temp_r0 = M2C_FIELD(phi_r6, u8 *, 0);
            M2C_FIELD(phi_r6, u8 *, 1) = temp_r0;
            M2C_FIELD(phi_r6, u8 *, 2) = temp_r0;
            if (M2C_FIELD(phi_r6, u8 *, 2) & 8) {
                M2C_FIELD(phi_r6, u8 *, 4) = (u8) (M2C_FIELD(phi_r6, u8 *, 4) & 0xFFFFFFFB);
            }
        }
        temp_r6 = (unsigned char *) (phi_r6 + 7);
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3_2 = M2C_FIELD(phi_r6, u8 *, 7);
            if (temp_r3_2 & 4) {
                M2C_FIELD(phi_r6, u8 *, 7) = (u8) (temp_r3_2 | 8);
            }
            temp_r0_2 = M2C_FIELD(phi_r6, u8 *, 7);
            M2C_FIELD(temp_r6, u8 *, 1) = temp_r0_2;
            M2C_FIELD(temp_r6, u8 *, 2) = temp_r0_2;
            if (M2C_FIELD(temp_r6, u8 *, 2) & 8) {
                M2C_FIELD(temp_r6, u8 *, 4) = (u8) (M2C_FIELD(temp_r6, u8 *, 4) & 0xFFFFFFFB);
            }
        }
        temp_ctr = phi_ctr - 1;
        phi_r6 = (int *) (temp_r6 + 7);
        *((s32 *) &phi_ctr) = temp_ctr;
    } while (temp_ctr);
}
