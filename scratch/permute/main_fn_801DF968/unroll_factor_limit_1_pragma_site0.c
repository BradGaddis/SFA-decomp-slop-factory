#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_801DE2E4();                        /* extern */
extern u32 fn_801DF2A4();                          /* extern */

void fn_801DF968(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r4_2;
    u32 temp_r4_3;
    void *temp_r4;
    s32 phi_r29;
    s32 phi_r28;
    s32 phi_r6;

    M2C_FIELD(arg0, s32 *, 0xB8) = (s32) (M2C_FIELD(arg0, s32 *, 0xB8) + 1);
    if (arg2 >= 0x800U) {
        if (arg1 == 0) {
            return;
        }
        temp_r3 = fn_801DF2A4(arg1, arg2);
        if (temp_r3 != 0) {
            if ((fn_801DF00C(temp_r3, (u32) &sp18) == 0) || (sp18 == 0)) {
                fn_801DF278((void *) temp_r3);
                return;
            }
            phi_r29 = 0;
            if ((fn_801DEF1C(temp_r3, 0xE0U, (u32) &sp10, ((s32)0), ((s32)0), ((s32)0)) == 0) || (sp10 == 0)) {
                phi_r29 = 0;
            } else if (fn_801DD5F0((void *) temp_r3, 0xE0, &sp14) == 0) {
                phi_r29 = 0;
            } else if (sp14 == 3) {
                phi_r29 = 1;
            }
            if (fn_801DE2E4(temp_r3, &spC) == 0) {
                phi_r28 = -1;
            } else {
                phi_r28 = spC;
            }
            if (fn_801DCB00(temp_r3, 0xE0U, (u32) &sp8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)) == 0) {
                phi_r6 = 0x11;
            } else {
                switch (sp8) {
                case 1:
                    phi_r6 = 0x21;
                    break;
                case 3:
                    phi_r6 = 0x51;
                    break;
                case 6:
                    phi_r6 = 0x61;
                    break;
                default:
                case 0:
                case 2:
                case 4:
                case 5:
                case 7:
                case 8:
                    phi_r6 = 0x11;
                    break;
                }
            }
            temp_r4 = (void *) (arg0 + (M2C_FIELD(arg0, u32 *, 0xC0) * 0x14));
            M2C_FIELD(temp_r4, s32 *, 0xC8) = (s32) (M2C_FIELD(arg0, s32 *, 0xB8) - 1);
            M2C_FIELD(temp_r4, s32 *, 0xCC) = phi_r29;
            M2C_FIELD(temp_r4, s32 *, 0xD0) = phi_r28;
            M2C_FIELD(temp_r4, s32 *, 0xD4) = phi_r6;
            M2C_FIELD(temp_r4, s32 *, 0xC4) = 1;
            M2C_FIELD(arg0, u32 *, 0xC0) = (u32) (M2C_FIELD(arg0, u32 *, 0xC0) + 1);
            temp_r4_2 = M2C_FIELD(arg0, u32 *, 0xC0);
            temp_r4_3 = temp_r4_2 >> 0x1FU;
            temp_r0 = (temp_r4_2 << 0x1D) - temp_r4_3;
            M2C_FIELD(arg0, u32 *, 0xC0) = (u32) (((temp_r0 << 3) | (temp_r0 >> 0x1DU)) + temp_r4_3);
            fn_801DF278((void *) temp_r3);
        }
    }
}
