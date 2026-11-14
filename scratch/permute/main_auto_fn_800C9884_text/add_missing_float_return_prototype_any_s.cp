#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DB04(M2C_UNK);
extern "C" M2C_UNK fn_8001DBB8(M2C_UNK);
extern "C" M2C_UNK fn_8008ABB4();
extern "C" M2C_UNK fn_80162610(M2C_UNK);
extern "C" M2C_UNK fn_801752A4();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D27F8;
__declspec(section ".data") extern M2C_UNK lbl_802D284C;
__declspec(section ".data") extern M2C_UNK lbl_802D6DA0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern "C" u32 lbl_80385AE8;
extern "C" u32 lbl_80385B14;
extern "C" s32 lbl_80385B28;
extern "C" u32 lbl_80386198;
extern "C" u32 lbl_8038619C;
extern "C" s32 lbl_803861A0;
extern "C" f32 lbl_803862C8;
extern "C" const f32 lbl_8038938C;

extern "C" void fn_800C9884(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f6;
    f32 __attribute__((aligned(16))) temp_f8;
    f32 temp_f7;
    s32 *temp_r4;
    s32 *temp_r4_2;
    s32 temp_ctr_2;
    s32 temp_r10;
    s32 temp_r6_3;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r9;
    u32 temp_ctr;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r8;
    void *temp_r6;
    void *temp_r6_2;
    s32 *phi_r4;
    u8 *phi_r6;
    u32 phi_ctr;
    s32 *phi_r4_2;
    u8 *phi_r6_2;
    s32 phi_ctr_2;
    u32 phi_r0;
    s32 phi_r7;
    void *phi_r3;

    if ((u32) lbl_8038619C != (u32) lbl_80385AE8) {
        temp_r9 = lbl_803861A0 * 4;
        temp_r7 = lbl_803861A0 - 1;
        lbl_8038619C = lbl_80385AE8;
        *((u8 *)&lbl_802D27F8 + temp_r9) = lbl_80386198 - lbl_80385B28;
        temp_r10 = temp_r7 * 4;
        temp_r6 = (u8 *)&lbl_802D284C + temp_r10;
        temp_r4 = (int *) ((u8 *)&lbl_802D27F8 + temp_r10);
        M2C_FIELD(((u8 *)&lbl_802D284C + temp_r9), s32 *, -4) = (s32) (*((u8 *)&lbl_802D27F8 + temp_r9) + 0x40000);
        phi_r4 = temp_r4;
        phi_r6 = (unsigned char *) (temp_r6);
        phi_r4_2 = temp_r4;
        phi_r6_2 = (unsigned char *) (temp_r6);
        phi_r7 = temp_r7;
        if (0 < temp_r7) {
            temp_r0 = (u32) temp_r7 >> 3U;
            phi_ctr = temp_r0;
            if (temp_r0) {
                do {
                    M2C_FIELD(phi_r6, s32 *, -4) = (s32) (M2C_FIELD(phi_r4, s32 *, 0) + M2C_FIELD(phi_r6, s32 *, 0));
                    M2C_FIELD(phi_r6, s32 *, -8) = (s32) (M2C_FIELD(phi_r4, s32 *, -4) + M2C_FIELD(phi_r6, s32 *, -4));
                    M2C_FIELD(phi_r6, s32 *, -0xC) = (s32) (M2C_FIELD(phi_r4, s32 *, -8) + M2C_FIELD(phi_r6, s32 *, -8));
                    M2C_FIELD(phi_r6, s32 *, -0x10) = (s32) (M2C_FIELD(phi_r4, s32 *, -0xC) + M2C_FIELD(phi_r6, s32 *, -0xC));
                    M2C_FIELD(phi_r6, s32 *, -0x14) = (s32) (M2C_FIELD(phi_r4, s32 *, -0x10) + M2C_FIELD(phi_r6, s32 *, -0x10));
                    M2C_FIELD(phi_r6, s32 *, -0x18) = (s32) (M2C_FIELD(phi_r4, s32 *, -0x14) + M2C_FIELD(phi_r6, s32 *, -0x14));
                    M2C_FIELD(phi_r6, s32 *, -0x1C) = (s32) (M2C_FIELD(phi_r4, s32 *, -0x18) + M2C_FIELD(phi_r6, s32 *, -0x18));
                    temp_r4_2 = phi_r4 - 0x20;
                    temp_r6_2 = phi_r6 - 0x20;
                    M2C_FIELD(phi_r6, s32 *, -0x20) = (s32) (M2C_FIELD(phi_r4, s32 *, -0x1C) + M2C_FIELD(phi_r6, s32 *, -0x1C));
                    temp_ctr = phi_ctr - 1;
                    phi_r4 = temp_r4_2;
                    phi_r6 = (unsigned char *) (temp_r6_2);
                    phi_ctr = temp_ctr;
                    phi_r4_2 = temp_r4_2;
                    phi_r6_2 = (unsigned char *) (temp_r6_2);
                } while (temp_ctr != 0);
                temp_r7_2 = temp_r7 & 7;
                phi_r7 = temp_r7_2;
                if (temp_r7_2 != 0) {
                    goto block_5;
                }
            } else {
block_5:
                phi_ctr_2 = phi_r7;
                do {
                    M2C_FIELD(phi_r6_2, s32 *, -4) = (s32) (phi_r4_2 + M2C_FIELD(phi_r6_2, s32 *, 0));
                    temp_ctr_2 = phi_ctr_2 - 1;
                    phi_r4_2 -= 4;
                    phi_r6_2 -= 4;
                    phi_ctr_2 = temp_ctr_2;
                } while (temp_ctr_2 != 0);
            }
        }
        lbl_80386198 = 0x180000;
        lbl_803861A0 = 0;
    }
    /* add `extern f32 fn_801752A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_801752A4();
    temp_r7_3 = lbl_803861A0 * 4;
    temp_r8 = *((u8 *)&lbl_802D284C + temp_r7_3);
    temp_r6_3 = lbl_80386198 - temp_r3;
    lbl_80386198 = temp_r3;
    *((u8 *)&lbl_802D27F8 + temp_r7_3) = temp_r6_3;
    phi_r0 = 0x40000U;
    if (temp_r8 != 0U) {
        phi_r0 = temp_r8;
    }
    M2C_FIELD(arg0, u32 *, 0x54) = phi_r0;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 2) {
        phi_r3 = (void *) (fn_8001DBB8( (M2C_UNK)(lbl_80385B14) ));
    } else {
        phi_r3 = (void *) (fn_8001DB04( (M2C_UNK)(lbl_80385B14) ));
    }
    if (phi_r3 != NULL) {
        temp_f7 = M2C_FIELD(phi_r3, f32 *, 0x74);
        temp_f6 = M2C_FIELD(phi_r3, f32 *, 0x70);
        temp_f8 = M2C_FIELD(phi_r3, f32 *, 0x78);
        M2C_FIELD(&lbl_802D6DA0, f32 *, 0) = temp_f6;
        M2C_FIELD(&lbl_802D6DA0, f32 *, 4) = temp_f7;
        M2C_FIELD(&lbl_802D6DA0, f32 *, 8) = temp_f8;
        lbl_803862C8 = -(M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) + (((f32) temp_f8 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + (((f32) temp_f6 * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + ((f32) temp_f7 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18)))));
    } else {
        M2C_FIELD(&lbl_802D6DA0, f32 *, 0) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
        M2C_FIELD(&lbl_802D6DA0, f32 *, 4) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
        M2C_FIELD(&lbl_802D6DA0, f32 *, 8) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
        lbl_803862C8 = lbl_8038938C;
    }
    fn_8008ABB4();
    fn_80162610(1);
}
