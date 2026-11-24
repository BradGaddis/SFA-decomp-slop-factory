#include "types.h"

extern void fn_18_5B48();
extern void fn_18_5B88();
extern void fn_18_5C08();
__declspec(section ".data") extern M2C_UNK lbl_18_data_0;
__declspec(section ".data") extern f32 lbl_18_rodata_160;
__declspec(section ".data") extern f32 lbl_18_rodata_164;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern const f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
__declspec(section ".data") extern f32 lbl_18_rodata_E0[];
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

extern void fn_8003C754(void *out, void *in);
extern void fn_800D335C(void *out, u32 a, u32 b, u32 c, void *d, void *e,
                        u32 f, u32 g, f32 h);
extern void fn_8001FDE0(void *obj);
extern void *fn_8003D1D4(void *a, void *b, s32 c, u32 d);
extern void fn_8002010C(void *a, u32 b, u32 c);
extern s32 fn_8003C9A4(u32 a, u32 b);
extern void fn_8009145C(u32 a, void *b, u32 c, u32 d, f32 e, f32 f);
extern void fn_80067B58(void);
extern void fn_8003CFD0(void *a, void *b);

void fn_18_55C4(u8 * __restrict arg0) {
    u8 *self = arg0;
    u8 *base = (u8 *) &lbl_18_data_0;
    u8 frame[0x4c];
    f32 var_f1;
    s16 temp_r3_2;
    s32 temp_r0_2;
    s32 temp_r28;
    s32 var_r26;
    s32 var_r27;
    void *temp_r3;
    u8 temp_r0;
    void *temp_r6;

    if ((u8) M2C_FIELD(self, u8 *, 0x118) == 0) {
        goto block_3;
    }
    if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
        goto block_3;
    }
    M2C_FIELD(self, s8 *, 0xCC) = 0x1E;
    goto block_4;
block_3:
    M2C_FIELD(self, s8 *, 0xCC) = 0x11;
block_4:
    temp_r0 = M2C_FIELD(self, u8 *, 0x108);
    if (temp_r0 == 3) {
        goto block_9;
    }
    if (temp_r0 == 5) {
        goto block_9;
    }
    var_f1 = M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x16C);
    if (!(var_f1 < lbl_18_rodata_74)) {
        goto block_8;
    }
    var_f1 = -var_f1;
block_8:
    M2C_FIELD(self, s32 *, 0x90) = (s32) -var_f1;
    M2C_FIELD(self, s32 *, 0x94) = (s32) -((lbl_18_rodata_164 * M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x16C)) - (f32) M2C_FIELD(self, s16 *, 0x10A));
    goto block_10;
block_9:
    M2C_FIELD(self, s32 *, 0x94) = (s32) M2C_FIELD(self, s16 *, 0x10A);
block_10:
    temp_r0_2 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0_2 == 2) {
        goto block_23;
    }
    if (temp_r0_2 >= 2) {
        goto block_15;
    }
    if (temp_r0_2 == 0) {
        goto block_18;
    }
    if (temp_r0_2 >= 0) {
        goto block_21;
    }
    return;
block_15:
    if (temp_r0_2 == 4) {
        goto block_37;
    }
    if (temp_r0_2 >= 4) {
        goto block_39;
    }
    goto block_25;
block_18:
    if ((u8) M2C_FIELD(self, u8 *, 0x118) == 0) {
        goto block_20;
    }
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_7C;
    M2C_FIELD(self, s32 *, 0x34) = 3;
    goto block_25;
block_20:
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_74;
    M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_18_rodata_7C;
    *(s32 *) (frame + 0x3C) = 0;
    *(f32 *) (frame + 0x40) = lbl_18_rodata_160;
    *(s32 *) (frame + 0x38) = (s32) (lbl_18_rodata_90 * (M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x100) + M2C_FIELD(self, f32 *, 0x10C)));
    fn_8003C754((void *) (frame + 0x44), (void *) (frame + 0x38));
    *(s16 *) (frame + 0x10) = 0;
    {
        f32 *pA = (f32 *) (base + 0x4A8);
        f32 *pB = (f32 *) (base + 0x4B4);
        pA += M2C_FIELD(self, u8 *, 0x109);
        pB += M2C_FIELD(self, u8 *, 0x109);
        *(f32 *) (frame + 0x48) = *pA;
        *(s16 *) (frame + 0x12) = (s16) *(s32 *) (frame + 0x38);
        *(s16 *) (frame + 0x14) = 0;
        fn_800D335C((void *) (frame + 0x18), 0U, 0U, 0x26CU, (void *) ((volatile u8 *) frame + 0x44), (void *) (frame + 0x10), 0U, 1U, *pB);
    }
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
block_21:
    M2C_FIELD(self, f32 *, 0x110) = (f32) (M2C_FIELD(self, f32 *, 0x110) + lbl_80385B08);
    if (M2C_FIELD(self, f32 *, 0x110) >= lbl_18_rodata_7C) {
        M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_7C;
        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    }
    return;
block_23:
    M2C_FIELD(self, f32 *, 0x114) = (f32) (M2C_FIELD(self, f32 *, 0x114) - lbl_80385B08);
    if (M2C_FIELD(self, f32 *, 0x114) <= lbl_18_rodata_74) {
        M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_18_rodata_74;
        M2C_FIELD(self, u8 *, 0x118) = 1U;
        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    }
    return;
block_25:
    fn_8001FDE0(self);
    if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
        goto block_27;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(self, void **, 0x100), u8 *, 0x108) == 0) {
        goto block_39;
    }
block_27:
    temp_r6 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r6, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x110) | (1 << M2C_FIELD(self, u8 *, 0x108)));
    temp_r6 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r6, s32 *, 0x10C) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x10C) | (1 << M2C_FIELD(self, u8 *, 0x108)));
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_18_rodata_74;
    if ((u8) M2C_FIELD(M2C_FIELD(self, void **, 0x100), u8 *, 0x108) != 0) {
        goto block_29;
    }
    *(s32 *) (frame + 0x20) = (s32) (lbl_18_rodata_90 * (M2C_FIELD(M2C_FIELD(self, void **, 0x104), f32 *, 0x100) + M2C_FIELD(self, f32 *, 0x10C)));
    *(f32 *) (frame + 0x28) = lbl_18_rodata_E0[0];
    *(s32 *) (frame + 0x24) = 0;
    fn_8003C754((void *) (frame + 0x2C), (void *) (frame + 0x20));
    *(s16 *) (frame + 0x00) = 0;
    {
        f32 *pA = (f32 *) (base + 0x490);
        f32 *pB = (f32 *) (base + 0x49C);
        pA += M2C_FIELD(self, u8 *, 0x109);
        pB += M2C_FIELD(self, u8 *, 0x109);
        *(f32 *) (frame + 0x30) = *pA;
        *(s16 *) (frame + 0x02) = (s16) *(s32 *) (frame + 0x20);
        *(s16 *) (frame + 0x04) = 0;
        fn_800D335C((void *) (frame + 0x08), 0U, 0U, 0x26BU, (void *) ((volatile u8 *) frame + 0x2C), (void *) (frame + 0x00), 0U, 1U, *pB);
    }
block_29:
    var_r27 = 0;
    var_r26 = var_r27;
    {
        s32 *p = (s32 *) (base + 0x478);
        p += M2C_FIELD(self, u8 *, 0x109);
        temp_r28 = *p;
    }
    goto loop_33;
block_30:
    temp_r3 = fn_8003D1D4(&lbl_802B2900, self, -1, 0x180);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, void **, 0xC0) = self;
        {
            s32 *p = (s32 *) (base + 0x484);
            p += M2C_FIELD(self, u8 *, 0x109);
            M2C_FIELD(temp_r3, void **, 0xC4) = (void *) (*p + var_r26);
        }
        fn_8002010C(temp_r3, 1U, 0U);
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), s32 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x90) = fn_8003C9A4(0, 0xFFFF);
        M2C_FIELD(temp_r3, s32 *, 0x94) = fn_8003C9A4(0, 0xFFFF);
        M2C_FIELD(temp_r3, s32 *, 0x98) = fn_8003C9A4(0, 0xFFFF);
        M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0xC4), f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_18_rodata_74;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_5C08);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_18_5B88);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5B48);
    }
    var_r26 += 0x10;
    var_r27 += 1;
loop_33:
    if (var_r27 < temp_r28) {
        goto block_30;
    }
    fn_8009145C(0x39U, (void *) (self + 0x70), 0U, 0U, lbl_18_rodata_7C, lbl_18_rodata_74);
    if ((s16) M2C_FIELD(self, s16 *, 0xDC) >= 0) {
        fn_80067B58();
        M2C_FIELD(self, s16 *, 0xDC) = -1;
    }
block_36:
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_37:
    if ((u16) M2C_FIELD(self, u16 *, 8) != 0) {
        goto block_39;
    }
    temp_r6 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r6, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x110) & ~(1 << M2C_FIELD(self, u8 *, 0x108)));
    temp_r6 = M2C_FIELD(self, void **, 0x100);
    M2C_FIELD(temp_r6, s32 *, 0x114) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x114) | (1 << M2C_FIELD(self, u8 *, 0x108)));
    fn_8003CFD0(&lbl_802B2900, self);
block_39:
    return;
}
