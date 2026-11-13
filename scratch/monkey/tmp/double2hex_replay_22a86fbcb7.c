#include "types.h"

void *long2str_801F8DA4(s32, s32, s32 *, s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK @stringBase0_8021CB18;

u32 double2hex_801F8758(s32 arg0, void *arg1, u32 arg2, u32 arg3, f64 farg0) {
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    s8 sp35;
    s8 sp34;
    s8 sp33;
    s8 sp32;
    s8 sp31;
    s8 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    f64 sp18;
    s16 sp12;
    s8 sp10;
    f64 sp8;
    s32 temp_ctr;
    s32 temp_r8;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r5;
    u8 temp_r0;
    u8 temp_r7;
    u8 *temp_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    u8 *temp_r4_4;
    u32 phi_r8;
    s8 phi_r3;
    s8 phi_r0;
    u8 *phi_r4;
    s32 phi_ctr;
    u8 *phi_r4_2;
    u8 *phi_r4_3;
    u8 *phi_r4_4;
    u32 phi_r30;
    u32 phi_r30_2;
    u32 phi_r4_5;

    sp8 = farg0;
    sp18 = farg0;
    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) > 0x1FD) {
        return 0U;
    }
    sp10 = 0;
    sp12 = 0x20;
    fn_801F3ACC((u32) &sp10, (u32) &sp40, arg2, arg3);
    if (sp45 == 0x49) {
        if ((*( s16 *)(void *)&(sp18)) & 0x8000) {
            temp_r30 = arg0 - 5;
            phi_r30 = temp_r30;
            if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x41) {
                fn_801FA8E4(temp_r30, (u32) (&@stringBase0_8021CB18 + 1), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r30, (u32) (&@stringBase0_8021CB18 + 6), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            }
        } else {
            temp_r30_2 = arg0 - 4;
            phi_r30 = temp_r30_2;
            if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x41) {
                fn_801FA8E4(temp_r30_2, (u32) (&@stringBase0_8021CB18 + 0xB), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r30_2, (u32) (&@stringBase0_8021CB18 + 0xF), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            }
        }
        return phi_r30;
    }
    if (sp45 == 0x4E) {
        if ((*( u8 *)(void *)&(sp8)) & 0x80) {
            temp_r30_3 = arg0 - 5;
            phi_r30_2 = temp_r30_3;
            if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x41) {
                fn_801FA8E4(temp_r30_3, (u32) (&@stringBase0_8021CB18 + 0x13), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r30_3, (u32) (&@stringBase0_8021CB18 + 0x18), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            }
        } else {
            temp_r30_4 = arg0 - 4;
            phi_r30_2 = temp_r30_4;
            if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x41) {
                fn_801FA8E4(temp_r30_4, (u32) (&@stringBase0_8021CB18 + 0x1D), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r30_4, (u32) (&@stringBase0_8021CB18 + 0x21), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            }
        }
        return phi_r30_2;
    }
    sp30 = 1;
    sp31 = 1;
    sp32 = 0;
    sp33 = 0;
    sp34 = 0;
    sp35 = 0x64;
    sp38 = 0;
    sp3C = 1;
    sp20 = (s32) sp30;
    sp24 = (s32) sp34;
    sp28 = 0;
    sp2C = 1;
    temp_r3 = long2str_801F8DA4((s16) (((u32) (*( s16 *)(void *)&(sp18)) >> 4U) & 0x7FF) - 0x3FF, arg0, &sp20, (s32) sp30, 0x64, 0, 1);
    if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x61) {
        temp_r4 = temp_r3 - 1;
        M2C_FIELD(temp_r3, s8 *, -1) = 0x70;
        phi_r4 = temp_r4;
        phi_r4_2 = temp_r4;
        phi_r4_3 = temp_r4;
    } else {
        temp_r4_2 = temp_r3 - 1;
        M2C_FIELD(temp_r3, s8 *, -1) = 0x50;
        phi_r4 = temp_r4_2;
        phi_r4_2 = temp_r4_2;
        phi_r4_3 = temp_r4_2;
    }
    temp_r8 = M2C_FIELD(arg1, s32 *, 0xC);
    phi_r8 = (u32) temp_r8;
    phi_ctr = temp_r8;
    if (temp_r8 >= 1) {
        do {
            temp_r5 = phi_r8 >> 0x1FU;
            temp_r7 = *(&sp8 + (((s32) (temp_r5 + phi_r8) >> 1) + 1));
            phi_r3 = (s8) ((temp_r7 >> 4U) & 0xF);
            if ((((phi_r8 & 1) ^ temp_r5) - temp_r5) != 0) {
                phi_r3 = temp_r7 & 0xF;
            }
            if (phi_r3 < 0xA) {
                phi_r0 = phi_r3 + 0x30;
            } else if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x61) {
                phi_r0 = phi_r3 + 0x57;
            } else {
                phi_r0 = phi_r3 + 0x37;
            }
            temp_r4_3 = phi_r4 - 1;
            M2C_FIELD(phi_r4, s8 *, -1) = phi_r0;
            temp_ctr = phi_ctr - 1;
            phi_r8 -= 1;
            phi_r4 = temp_r4_3;
            phi_ctr = temp_ctr;
            phi_r4_2 = temp_r4_3;
            phi_r4_3 = temp_r4_3;
        } while (temp_ctr != 0);
    }
    if (((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) || ((u8) M2C_FIELD(arg1, u8 *, 3) != 0)) {
        M2C_FIELD(phi_r4_2, s8 *, -1) = 0x2E;
        phi_r4_3 = phi_r4_2 - 1;
    }
    M2C_FIELD(phi_r4_3, s8 *, -1) = 0x31;
    if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x61) {
        M2C_FIELD(phi_r4_3, s8 *, -2) = 0x78;
        phi_r4_4 = phi_r4_3 - 2;
    } else {
        M2C_FIELD(phi_r4_3, s8 *, -2) = 0x58;
        phi_r4_4 = phi_r4_3 - 2;
    }
    temp_r4_4 = phi_r4_4 - 1;
    M2C_FIELD(phi_r4_4, s8 *, -1) = 0x30;
    phi_r4_5 = (u32) temp_r4_4;
    if ((*( s16 *)(void *)&(sp18)) & 0x8000) {
        M2C_FIELD(temp_r4_4, s8 *, -1) = 0x2D;
        phi_r4_5 = (u32) (temp_r4_4 - 1);
    } else {
        temp_r0 = M2C_FIELD(arg1, u8 *, 1);
        if (temp_r0 == 1) {
            M2C_FIELD(temp_r4_4, s8 *, -1) = 0x2B;
            phi_r4_5 = (u32) (temp_r4_4 - 1);
        } else if (temp_r0 == 2) {
            M2C_FIELD(temp_r4_4, s8 *, -1) = 0x20;
            phi_r4_5 = (u32) (temp_r4_4 - 1);
        }
    }
    return phi_r4_5;
}