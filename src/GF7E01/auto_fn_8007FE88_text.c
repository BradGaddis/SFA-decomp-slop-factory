#include "types.h"

f32 __fres(f32);
void fn_800139B8(void *dst, void *src, s32 n, void *src2);
void fn_800134B4(void *a, void *b, void *c);
void fn_80013454(void *a, void *b, void *c);
void fn_800135E8(void *a, void *b, s32 n, void *c);
void fn_800138A0(void *a, void *b, s32 n, void *c);
f32 fn_8015F068(s32);
f32 fn_8015EFD0(s32);
void fn_80011C68(void *a, void *b);
void fn_80014538(void *a, void *b, void *c);
void fn_8001475C(void *a, void *b);
void fn_80093B80(void *a, void *b, void *c);
void fn_8007A8F8(void *a);
void fn_8007F82C(void *a, void *b);
void fn_800934F4(void *a);
void fn_8007A608(void *a);
void fn_80094624(void *a, f32 b);
void fn_80094654(void *a, f32 b);

__declspec(section ".data") extern M2C_UNK lbl_8022BFD8;
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BF908;
extern void *lbl_80385190;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern const f32 lbl_803881D8;
extern const f32 lbl_803881DC;
extern const f32 lbl_803881E0;
extern const f32 lbl_803881E4;
extern const f32 lbl_803881E8;
extern const f32 lbl_803881EC;
extern const f32 lbl_803881F0;
extern const f32 lbl_80388238;

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    f32 f0;
    f32 f1;
    f32 f2;
} Head;

typedef struct {
    u32 w[12];
} Mtx;

void fn_8007FE88(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 *a;
    u8 *g1;
    u8 *g2;
    u8 *g3;
    u8 *g4;
    u8 *g5;
    Head h;
    Mtx m3;
    Mtx m2;
    Mtx m1;
    Mtx m0;
    s16 temp_r10;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 var_r3;
    s32 i;
    u8 *temp_r27;
    u8 *temp_r5;
    u8 *pf;
    s32 t;

    a = (u8 *) arg0;
    g2 = (u8 *) &lbl_8022BFD8;
    g4 = (u8 *) &lbl_802BF908;

    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0 && (s8) M2C_FIELD(a, u8 *, 0x1FA) != 0) {
        fn_800139B8(&m3, a + 0x1E6, 4, 0);
        fn_800134B4(&m3, &m3, a + 0x274);
        fn_80013454(&h.f0, (u8 *) g2 + 0x1F8, &m3);
        h.a = 0;
        h.b = 0;
        h.c = 0;
        fn_800135E8(&m3, &h.a, 4, 0);
        temp_r10 = (s16) (h.b + 0x8000);
        h.b = temp_r10;
        temp_r27 = (u8 *) &lbl_8029B2F0 + (s8) M2C_FIELD(a, u8 *, 0x1FA) * 0xBC;
        M2C_FIELD(temp_r27, f32 *, 0) = h.f0;
        M2C_FIELD(temp_r27, f32 *, 4) = h.f1;
        M2C_FIELD(temp_r27, f32 *, 8) = h.f2;
        M2C_FIELD(temp_r27, s16 *, 0xC) = h.a;
        M2C_FIELD(temp_r27, s16 *, 0xE) = temp_r10;
        M2C_FIELD(temp_r27, s16 *, 0x10) = h.c;
        M2C_FIELD(temp_r27, s16 *, 0x12) = 4;
        fn_800139B8(temp_r27 + 0x2C, &h.a, 4, &h.f0);
        fn_800138A0(temp_r27 + 0x5C, &h.a, 4, &h.f0);
        M2C_FIELD(temp_r27, s16 *, 0x14) = 0x2AAA;
        M2C_FIELD(temp_r27, f32 *, 0x18) = lbl_803881D8;
        M2C_FIELD(temp_r27, f32 *, 0x1C) = lbl_803881DC;
        M2C_FIELD(temp_r27, f32 *, 0x24) = lbl_803881E0;
        M2C_FIELD(temp_r27, f32 *, 0x28) = lbl_803881E4;
        M2C_FIELD(temp_r27, f32 *, 0x20) = lbl_803881E8;
        temp_f31 = fn_8015F068((s32) (M2C_FIELD(temp_r27, s16 *, 0x14) >> 1));
        temp_f1 = fn_8015EFD0((s32) (M2C_FIELD(temp_r27, s16 *, 0x14) >> 1));
        temp_f2 = __fres(temp_f31);
        temp_f3 = lbl_803881E0 * temp_f1;
        temp_f0 = __fres(temp_f1);
        temp_f4 = temp_f3 / temp_f31;
        temp_f3 = __fres(temp_f4);
        M2C_FIELD(temp_r27, f32 *, 0x8C) = temp_f4;
        M2C_FIELD(temp_r27, f32 *, 0x90) = temp_f3;
        M2C_FIELD(temp_r27, f32 *, 0x94) = temp_f31;
        M2C_FIELD(temp_r27, f32 *, 0x98) = temp_f1;
        M2C_FIELD(temp_r27, f32 *, 0x9C) = temp_f2;
        M2C_FIELD(temp_r27, f32 *, 0xA0) = temp_f0;
        M2C_FIELD(lbl_80385190, s16 *, 0xB8) = (s16) (s8) M2C_FIELD(a, u8 *, 0x1FA);
        M2C_FIELD(lbl_80385190, s16 *, 0xBA) = (s16) (s8) M2C_FIELD(a, u8 *, 0x1FA);
    }
    { volatile f32 *v = (volatile f32 *)(g4 + 0x9F8); v[0] = M2C_FIELD(a, f32 *, 0x13C); v[1] = M2C_FIELD(a, f32 *, 0x140); v[2] = M2C_FIELD(a, f32 *, 0x144); }
    if ((M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x20) || ((s8) M2C_FIELD(a, u8 *, 0x3A3) != 0)) {
        M2C_FIELD(a, s8 *, 0x10C) = 0;
        M2C_FIELD(a, s8 *, 0x10D) = 0;
        M2C_FIELD(a, s8 *, 0x10E) = 0;
        M2C_FIELD(a, s8 *, 0x10F) = 0;
        M2C_FIELD(a, s8 *, 0x110) = 0;
        M2C_FIELD(a, s8 *, 0x111) = 0;
        M2C_FIELD(a, s8 *, 0x112) = 0;
        M2C_FIELD(a, s8 *, 0x113) = 0;
        M2C_FIELD(a, s8 *, 0x114) = 0;
        M2C_FIELD(a, s8 *, 0x115) = 0;
        M2C_FIELD(a, s8 *, 0x128) = 0;
        M2C_FIELD(a, s8 *, 0x116) = 0;
        M2C_FIELD(a, s8 *, 0x117) = 0;
        M2C_FIELD(a, s8 *, 0x118) = 0;
        M2C_FIELD(a, s8 *, 0x119) = 0;
        M2C_FIELD(a, s8 *, 0x11A) = 0;
        M2C_FIELD(a, s8 *, 0x11B) = 0;
        M2C_FIELD(a, s8 *, 0x11C) = 0;
        M2C_FIELD(a, s8 *, 0x11D) = 0;
        M2C_FIELD(a, s16 *, 0x11E) = 0;
        M2C_FIELD(a, s16 *, 0x120) = 0;
        M2C_FIELD(a, s16 *, 0x122) = 0;
        M2C_FIELD(a, s16 *, 0x124) = 0;
        M2C_FIELD(a, s16 *, 0x126) = 0;
        M2C_FIELD(a, s16 *, 0x12C) = 0;
        M2C_FIELD(a, s8 *, 0x12B) = 0;
        M2C_FIELD(a, s8 *, 0x129) = 0;
        M2C_FIELD(a, s8 *, 0x12A) = 0;
    } else {
        g3 = (u8 *) &lbl_8029A8B0;
        {
            s32 idx = (s8) M2C_FIELD(a, u8 *, 0x1FA);
            s32 fidx = (s8) M2C_FIELD(a, u8 *, 0x136);
            void (*fp)(u8 *, u8 *);
            fp = *(void (**)(u8 *, u8 *))((u8 *) g2 + 0x1A0 + fidx * 4);
            fp((u8 *) arg0, g3 + idx * 0x98);
        }
        {
            s16 v = M2C_FIELD(a, s16 *, 0x11E);
            if (v > 0xEC) {
                M2C_FIELD(a, s16 *, 0x11E) = 0xEC;
            } else if (v < -0xC0) {
                M2C_FIELD(a, s16 *, 0x11E) = -0xC0;
            }
        }
        temp_r5 = g3 + (s8) M2C_FIELD(a, u8 *, 0x1FA) * 0x98;
        if ((s8) M2C_FIELD(a, u8 *, 0x136) >= 3) {
            M2C_FIELD(a, s8 *, 0x118) = 0;
            M2C_FIELD(a, s8 *, 0x119) = 0;
        } else if ((M2C_FIELD(temp_r5, s16 *, 0x70) | (M2C_FIELD(temp_r5, s16 *, 0x6E) | (M2C_FIELD(temp_r5, s16 *, 0x58) | (M2C_FIELD(temp_r5, s16 *, 0x56) | (M2C_FIELD(temp_r5, s16 *, 0x5A) | M2C_FIELD(temp_r5, s16 *, 0x5C)))))) == 0) {
            if ((s32) M2C_FIELD(temp_r5, s32 *, 8) == 0) {
                M2C_FIELD(a, s8 *, 0x118) = 1;
            } else {
                M2C_FIELD(a, s8 *, 0x118) = 0;
            }
            if (!(M2C_FIELD(temp_r5, u32 *, 8) & 0xFFEF)) {
                M2C_FIELD(a, s8 *, 0x119) = 1;
            } else {
                M2C_FIELD(a, s8 *, 0x119) = 0;
            }
        } else {
            M2C_FIELD(a, s8 *, 0x118) = 0;
            M2C_FIELD(a, s8 *, 0x119) = 0;
        }
    }
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1 && M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5) {
        if ((s8) M2C_FIELD(a, u8 *, 0x3A2) != 0) {
            M2C_FIELD(a, s8 *, 0x116) = 1;
        } else {
            M2C_FIELD(a, s8 *, 0x116) = 0;
        }
    }
    if ((u32) M2C_FIELD(a, u32 *, 0x32C) != (u32) M2C_FIELD(a, u32 *, 0x354)) {
        for (i = 0; i < 6; i++) {
            *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x354) + 0x708 + i * 0x120 + 0x00) = *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x32C) + 0x708 + i * 0x120 + 0x00);
            *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x354) + 0x708 + i * 0x120 + 0x30) = *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x32C) + 0x708 + i * 0x120 + 0x30);
            *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x354) + 0x708 + i * 0x120 + 0x60) = *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x32C) + 0x708 + i * 0x120 + 0x60);
            *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x354) + 0x708 + i * 0x120 + 0x90) = *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x32C) + 0x708 + i * 0x120 + 0x90);
            *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x354) + 0x708 + i * 0x120 + 0xC0) = *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x32C) + 0x708 + i * 0x120 + 0xC0);
            *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x354) + 0x708 + i * 0x120 + 0xF0) = *(Mtx *) ((u8 *) M2C_FIELD(a, u32 *, 0x32C) + 0x708 + i * 0x120 + 0xF0);
        }
    }
    if ((s32) M2C_FIELD(a, u8 *, 0x1FE) != 0xA) {
        if (M2C_FIELD(a, void **, 0x104) != NULL) {
            M2C_FIELD(M2C_FIELD(a, void **, 0x104), f32 *, 0x218) = lbl_80388238;
        }
    }
    if (M2C_FIELD(a, u32 *, 0x2D4) != 0 && M2C_FIELD(M2C_FIELD(a, u32 *, 0x2D4), u32 *, 0) == M2C_FIELD(a, u32 *, 0x2D8)) {
        fn_80011C68(&m0, (u8 *) M2C_FIELD(a, u32 *, 0x2D4) + 0x40);
        fn_80014538(&m2, a + 0x2DC, &m0);
        fn_800135E8(&m2, a + 0x324, 4, a + 0x318);
        temp_f31 = M2C_FIELD(a, f32 *, 0x13C);
        temp_f30 = M2C_FIELD(a, f32 *, 0x140);
        temp_f29 = M2C_FIELD(a, f32 *, 0x144);
        fn_800134B4(a + 0x274, a + 0x274, &m2);
        fn_800135E8(a + 0x274, a + 0x154, 4, a + 0x13C);
        temp_f31 = M2C_FIELD(a, f32 *, 0x13C) - temp_f31;
        temp_f30 = M2C_FIELD(a, f32 *, 0x140) - temp_f30;
        temp_f29 = M2C_FIELD(a, f32 *, 0x144) - temp_f29;
        fn_800139B8(&m1, a + 0x1E0, 4, 0);
        fn_800134B4(&m1, &m1, &m2);
        fn_800135E8(&m1, a + 0x1E0, 4, 0);
        fn_8001475C(a + 0x2DC, &m0);
        M2C_FIELD(a, f32 *, 0x378) = temp_f31 * lbl_80385AF8;
        M2C_FIELD(a, f32 *, 0x37C) = temp_f30 * lbl_80385AF8;
        M2C_FIELD(a, f32 *, 0x380) = temp_f29 * lbl_80385AF8;
        M2C_FIELD(a, f32 *, 0x318) = temp_f31;
        M2C_FIELD(a, f32 *, 0x31C) = temp_f30;
        M2C_FIELD(a, f32 *, 0x320) = temp_f29;
    } else {
        M2C_FIELD(a, s8 *, 0x3A4) = 0;
        M2C_FIELD(a, f32 *, 0x378) = lbl_803881EC;
        M2C_FIELD(a, f32 *, 0x37C) = lbl_803881EC;
        M2C_FIELD(a, f32 *, 0x380) = lbl_803881EC;
    }
    {
        void (*fp)(u8 *);
        fp = *(void (**)(u8 *))((u8 *) &lbl_8022C1E0 + (s8) M2C_FIELD(a, u8 *, 0x1FE) * 0xC);
        if (fp != NULL) {
            fp((u8 *) arg0);
        }
    }
    var_r3 = (s8) M2C_FIELD(a, u8 *, 0x1FE);
    if (var_r3 != 0 && var_r3 != 0x15) {
        fn_80093B80(g4 + 0x5C0, g4 + 0x260, (u8 *) M2C_FIELD(a, u32 *, 0x32C));
        if (M2C_FIELD(a, s16 *, 0x336) != 0) {
            fn_80093B80(g4 + 0x5C0 + 0xD8, g4 + 0x260 + 0x1B0, a + 0x330);
            {
                s16 *sp16 = (s16 *) (g4 + 0x5C0);
                f32 *spf = (f32 *) (g4 + 0x260);
                pf = g2;
                for (i = 0; i < 36; i++) {
                    if ((s8) *pf != 0) {
                        sp16[0] = sp16[0x6C];
                        spf[0] = spf[0x6C];
                        sp16[1] = sp16[0x6D];
                        spf[1] = spf[0x6D];
                        sp16[2] = sp16[0x6E];
                        spf[2] = spf[0x6E];
                    }
                    pf++;
                    sp16 += 3;
                    spf += 3;
                }
            }
        }
        if ((s8) M2C_FIELD(a, u8 *, 0x217) != 0 && (s8) M2C_FIELD(a, u8 *, 0x1FC) == 0) {
            M2C_FIELD(g4 + 0x5C0, s16 *, 0xC) = (s16) (M2C_FIELD(g4 + 0x5C0, s16 *, 0xC) + M2C_FIELD(a, s16 *, 0x1F6));
            M2C_FIELD(g4 + 0x5C0, s16 *, 0x10) = (s16) (M2C_FIELD(g4 + 0x5C0, s16 *, 0x10) + M2C_FIELD(a, s16 *, 0x1F8));
        }
        for (i = 0; i < 0x24; i++) {
            fn_800139B8((u8 *) M2C_FIELD(a, u32 *, 0x32C) + (i * 0x30 + 0xDC8), g4 + 0x5C0 + i * 6, 0, g4 + 0x260 + i * 0xC);
        }
        fn_8007A8F8((u8 *) arg0);
        if (M2C_FIELD(a, u32 *, 0x108) != 0) {
            fn_8007F82C((u8 *) M2C_FIELD(a, u32 *, 0x108), (u8 *) arg0);
        }
        fn_800934F4((u8 *) M2C_FIELD(a, u32 *, 0x32C));
        fn_8007A608((u8 *) arg0);
        if ((s8) M2C_FIELD(a, u8 *, 0x1FE) != 9 || M2C_FIELD(a, f32 *, 0x260) <= lbl_803881EC) {
            fn_80094624((u8 *) M2C_FIELD(a, u32 *, 0x32C), M2C_FIELD(a, f32 *, 0x358));
            fn_80094654(a + 0x330, M2C_FIELD(a, f32 *, 0x35C));
        } else {
            fn_80094624((u8 *) M2C_FIELD(a, u32 *, 0x32C), lbl_803881EC);
            fn_80094654(a + 0x330, lbl_803881EC);
        }
        if ((s8) M2C_FIELD(a, u8 *, 0x217) != 0) {
            if ((s8) M2C_FIELD(a, u8 *, 0x218) != 0) {
                t = M2C_FIELD(a, s16 *, 0xEE);
                M2C_FIELD(a, s16 *, 0xEE) = (s16) ((f32) t - (lbl_803881F0 * lbl_80385B00));
                if (M2C_FIELD(a, s16 *, 0xEE) <= 0) {
                    M2C_FIELD(a, s16 *, 0xEE) = 0;
                    M2C_FIELD(a, s8 *, 0x218) = 0;
                }
            } else {
                t = M2C_FIELD(a, s16 *, 0xEE);
                M2C_FIELD(a, s16 *, 0xEE) = (s16) ((lbl_803881F0 * lbl_80385B00) + (f32) t);
                if (M2C_FIELD(a, s16 *, 0xEE) > 0x400) {
                    M2C_FIELD(a, s16 *, 0xEE) = 0x400;
                }
            }
        } else {
            M2C_FIELD(a, s16 *, 0xEE) = 0;
        }
    }
}
