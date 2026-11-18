#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_8025B278;
__declspec(section ".data") extern M2C_UNK lbl_8025B2CC;
extern "C" f32 lbl_803861C0;
extern "C" void *lbl_80386AF0;
extern "C" const s32 lbl_80389934;
extern "C" const f32 lbl_80389940;
extern "C" const f32 lbl_80389948;
extern "C" f32 lbl_8038994C;
extern "C" f32 lbl_80389950;
extern "C" const f32 lbl_80389954;
extern "C" const f32 lbl_80389958;

extern "C" u32 fn_800EFFD8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 *unksp37;
    u8 *unksp3B;
    u8 *unksp3F;
    u8 *unksp3E;
    u8 *unksp3D;
    s32 sp3C;                                       /* compiler-managed */
    f32 phi_f10;
    s32 sp34;
    f32 __attribute__((aligned(16))) sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f9;
    f32 temp_f9_2;
    s32 temp_ctr;
    s32 temp_r12;
    s8 *temp_r25;
    s8 *temp_r26;
    s8 *temp_r26_2;
    s8 *temp_r27;
    s8 *temp_r27_2;
    s8 *temp_r27_3;
    s8 *temp_r27_4;
    s8 *temp_r27_5;
    s8 *temp_r29;
    s8 *temp_r29_2;
    s8 *temp_r29_3;
    s8 *temp_r29_4;
    s8 *temp_r30;
    s8 *temp_r31;
    u8 temp_r11;
    s32 phi_r10;
    u8 *phi_r9;
    f32 phi_f11;
    f32 phi_f0;
    s32 phi_r11;
    s32 phi_ctr;
    f32 phi_f1;
    s32 sp38;

    sp3C = lbl_80389934;
    if ((u32) (M2C_FIELD(arg0, s32 *, 8) + 0x10000) != 0xFFFF) {
        sp3C = (s8) ((s32) ((sp3C & 0xFF) * (u8) M2C_FIELD(arg0, s32 *, 8)) >> 8);
        unksp3D = (unsigned char *) ((s8) ((s32) ((u32) unksp3D * M2C_FIELD(arg0, u8 *, 9)) >> 8));
        unksp3E = (unsigned char *) ((s8) ((s32) ((u32) unksp3E * M2C_FIELD(arg0, u8 *, 0xA)) >> 8));
        unksp3F = (unsigned char *) ((s8) ((s32) ((u32) unksp3F * M2C_FIELD(arg0, u8 *, 0xB)) >> 8));
    }
    sp8 = (s32) sp3C;
    phi_r10 = 0;
    phi_r9 = (unsigned char *) (arg0 + 0x24);
    phi_f0 = -M2C_FIELD(arg0, f32 *, 0x18);
loop_12:
    if (phi_r10 < (s32) (M2C_FIELD(arg0, s32 *, 0x14) - 1)) {
        sp38 = (s32) sp3C;
        sp34 = (s32) sp3C;
        temp_r11 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), u8 *, 0x32);
        unksp3B = (unsigned char *) ((s8) ((f32)(u32) unksp3B * (lbl_803861C0 * M2C_FIELD(phi_r9, f32 *, 8))));
        unksp37 = (unsigned char *) ((s8) ((f32)(u32) unksp37 * (lbl_803861C0 * M2C_FIELD(phi_r9, f32 *, 0x1C))));
        if (temp_r11 == 2) {
            phi_f10 = lbl_80389948;
        } else {
            phi_f10 = lbl_8038994C;
        }
        if (temp_r11 == 2) {
            phi_f1 = lbl_80389950;
        } else {
            phi_f1 = lbl_80389954;
        }
        temp_r25 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r25 + 1);
        *temp_r25 = 0x98;
        temp_r26 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r26 + 2);
        *temp_r26 = 0x2A;
        phi_f11 = lbl_80389940;
        phi_r11 = 0;
        phi_ctr = 0x15;
        do {
            temp_r26_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            sp2C = M2C_FIELD(phi_r9, f32 *, 4);
            temp_f9 = M2C_FIELD(phi_r9, f32 *, 0);
            sp24 = phi_f11;
            sp20 = phi_f0;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r26_2 + 4);
            temp_r12 = (phi_r11 % 20) * 4;
            temp_f6 = *((u8 *)&lbl_8025B278 + temp_r12);
            temp_f7 = *((u8 *)&lbl_8025B2CC + temp_r12);
            sp30 = temp_f9 * temp_f6;
            sp28 = temp_f9 * temp_f7;
            *temp_r26_2 = sp30;
            temp_r27 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27 + 4);
            *temp_r27 = sp2C;
            temp_r27_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_2 + 4);
            *temp_r27_2 = sp28;
            temp_r27_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_3 + 4);
            *temp_r27_3 = sp38;
            temp_r27_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_4 + 4);
            *temp_r27_4 = sp24;
            temp_r27_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_5 + 4);
            *temp_r27_5 = sp20;
            temp_f9_2 = M2C_FIELD(phi_r9, f32 *, 0x14);
            temp_r29 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            sp18 = M2C_FIELD(phi_r9, f32 *, 0x18);
            sp1C = temp_f9_2 * temp_f6;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r29 + 4);
            sp14 = temp_f9_2 * temp_f7;
            *temp_r29 = sp1C;
            temp_r29_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r29_2 + 4);
            *temp_r29_2 = sp18;
            temp_r29_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r29_3 + 4);
            *temp_r29_3 = sp14;
            temp_r29_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r29_4 + 4);
            *temp_r29_4 = sp34;
            sp10 = phi_f11;
            temp_r30 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            temp_f0 = phi_f0 + (phi_f10 / lbl_80389958);
            spC = phi_f0 + lbl_8038994C;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r30 + 4);
            *temp_r30 = sp10;
            temp_r31 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r31 + 4);
            *temp_r31 = spC;
            temp_ctr = phi_ctr - 1;
            phi_f11 += phi_f1 / lbl_80389958;
            phi_f0 = temp_f0;
            phi_r11 += 1;
            phi_ctr = temp_ctr;
        } while (temp_ctr != 0);
        phi_r10 += 1;
        phi_r9 += 0x14;
        phi_f0 = temp_f0 - (lbl_8038994C + (phi_f10 / lbl_80389958));
        goto loop_12;
    }
    return arg0;
}
