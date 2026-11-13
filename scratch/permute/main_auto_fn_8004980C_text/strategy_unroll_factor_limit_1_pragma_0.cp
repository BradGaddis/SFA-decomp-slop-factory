#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_80227558;
extern "C" u16 lbl_803851F0;

extern "C" u32 fn_8004980C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_ctr;
    s32 temp_ctr_2;
    u8 *temp_r11;
    u8 *temp_r4;
    u8 *temp_r6;
    u8 *temp_r8;
    u8 *temp_r9;
    u8 *temp_r9_2;
    s32 phi_r10_2;
    s32 phi_r6;
    u8 *phi_r7;
    u16 *phi_r8;
    s32 phi_ctr;
    s32 phi_r10;
    s32 phi_r4;
    u8 *phi_r6_2;
    u8 *phi_r7_2;
    s32 phi_ctr_2;

    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 2) {
        temp_r4 = (u8 *)&lbl_80227558 + 0x180;
        temp_r9 = temp_r4 + 2;
        M2C_FIELD(arg0, s32 *, 0xA8) = (s32) *(temp_r4 + (M2C_FIELD(arg0, u8 *, 0x15B) * 0x10));
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x168), s32 *, 0x68) = (s32) *(temp_r9 + (M2C_FIELD(arg0, u8 *, 0x15B) * 0x10));
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x16C), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + 2));
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x170), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + 4));
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x174), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + 6));
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x178), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + 8));
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x17C), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + 0xA));
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x180), s32 *, 0x68) = (s32) M2C_FIELD((temp_r4 + (M2C_FIELD(arg0, u8 *, 0x15B) * 0x10)), u16 *, 0xE);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x194), s32 *, 0x68) = 0x915;
        phi_r10 = 0;
        phi_r6 = 0;
        phi_r7 = (unsigned char *) ((void *) arg0);
        phi_r8 = &lbl_803851F0;
        phi_ctr = 2;
        do {
            if ((u8) M2C_FIELD(arg0 + (phi_r10 + 0x159), M2C_UNK *, 0) != 0) {
                temp_r11 = (u8 *)&lbl_80227558 + 0x1B0;
                M2C_FIELD(M2C_FIELD(phi_r7, void **, 0x184), s32 *, 0x68) = (s32) *(temp_r11 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + phi_r6 + 8));
                M2C_FIELD(M2C_FIELD(phi_r7, void **, 0x188), s32 *, 0x68) = (s32) *(temp_r11 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + phi_r6 + 0xA));
            } else {
                if ((u8) M2C_FIELD(arg0, u8 *, 0x101) == 2) {
                    M2C_FIELD(M2C_FIELD(phi_r7, void **, 0x184), s32 *, 0x68) = (s32) *phi_r8;
                } else {
                    M2C_FIELD(M2C_FIELD(phi_r7, void **, 0x184), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x1B0 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + phi_r6));
                }
                M2C_FIELD(M2C_FIELD(phi_r7, void **, 0x188), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x1B0 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x10) + phi_r6 + 2));
            }
            temp_ctr = phi_ctr - 1;
            phi_r10 += 1;
            phi_r6 += 4;
            phi_r7 += 8;
            phi_r8 += 2;
            phi_ctr = temp_ctr;
        } while (temp_ctr != 0);
        return arg0;
    }
    temp_r6 = (u8 *)&lbl_80227558 + 0x1E0;
    temp_r8 = temp_r6 + 2;
    temp_r9_2 = temp_r6 + 0xE;
    M2C_FIELD(arg0, s32 *, 0xA8) = (s32) *(temp_r6 + (M2C_FIELD(arg0, u8 *, 0x15B) * 0x16));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x168), s32 *, 0x68) = (s32) *(temp_r8 + (M2C_FIELD(arg0, u8 *, 0x15B) * 0x16));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x16C), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 2));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x170), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 4));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x174), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 6));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x178), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 8));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x17C), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 0xA));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x188), s32 *, 0x68) = (s32) *(temp_r9_2 + (M2C_FIELD(arg0, u8 *, 0x15B) * 0x16));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x18C), s32 *, 0x68) = (s32) *(temp_r9_2 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 2));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x190), s32 *, 0x68) = (s32) *(temp_r9_2 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 4));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x194), s32 *, 0x68) = (s32) *(temp_r9_2 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0x16) + 6));
    phi_r10_2 = 0;
    phi_r4 = 0;
    phi_r6_2 = (unsigned char *) ((void *) arg0);
    phi_r7_2 = (unsigned char *) ((void *) arg0);
    phi_ctr_2 = 2;
    do {
        if ((u8) M2C_FIELD(arg0 + (phi_r10_2 + 0x159), M2C_UNK *, 0) != 0) {
            M2C_FIELD(M2C_FIELD(phi_r6_2, void **, 0x180), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x224 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0xC) + phi_r4 + 8));
            M2C_FIELD(M2C_FIELD(phi_r7_2, void **, 0x18C), s32 *, 0x68) = -1;
            M2C_FIELD(M2C_FIELD(phi_r7_2, void **, 0x188), s32 *, 0x68) = -1;
        } else if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
            M2C_FIELD(M2C_FIELD(phi_r6_2, void **, 0x180), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x224 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0xC) + phi_r4 + 4));
        } else {
            M2C_FIELD(M2C_FIELD(phi_r6_2, void **, 0x180), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x224 + ((M2C_FIELD(arg0, u8 *, 0x15B) * 0xC) + phi_r4));
        }
        temp_ctr_2 = phi_ctr_2 - 1;
        phi_r10_2 += 1;
        phi_r4 += 2;
        phi_r6_2 += 4;
        phi_r7_2 += 8;
        phi_ctr_2 = temp_ctr_2;
    } while (temp_ctr_2 != 0);
    return arg0;
}
