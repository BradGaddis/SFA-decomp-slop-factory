#include "types.h"

extern void *lbl_10_bss_0;
__declspec(section ".data") extern M2C_UNK lbl_10_data_0;
extern const f32 lbl_10_rodata_38C;
extern const f32 lbl_10_rodata_42C;
extern const f32 lbl_10_rodata_430;
extern const f32 lbl_10_rodata_434;
extern M2C_UNK lbl_10_rodata_4B0;
extern M2C_UNK lbl_10_rodata_4B8;
extern M2C_UNK lbl_10_rodata_4C0;
extern M2C_UNK lbl_10_rodata_4C8;
extern M2C_UNK lbl_10_rodata_4DC;
extern M2C_UNK lbl_10_rodata_4EC;
extern M2C_UNK lbl_10_rodata_51C;
extern f64 lbl_10_rodata_550;
extern M2C_UNK lbl_8029A8B0;
extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_802BD0A0;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern u32 lbl_80385B10;
extern s32 lbl_80385B14;
extern s32 lbl_80385DE4;
extern s16 lbl_80385E2C;

extern s32 fn_800AC9F8(void *);
extern void fn_800B0F00(s32);
extern void fn_800714F8(void);
extern void fn_80071E58(void);
extern void fn_80071724(s32);
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8008D8A8(void *, s32);
extern void fn_80073084(void *, s32);
extern void fn_80072F98(void *, s32);
extern void fn_8003E968(void *, s32);
extern void fn_800F4F34(void);
extern void fn_800D35D0(void *, s32, s32);
extern s32 fn_800D35B8(void);
extern void fn_800D134C(s32, s32);
extern void fn_800A16BC(void *);
extern s32 fn_801F7320(void *, const void *, ...);
extern s32 fn_801F75F0(const void *, ...);
extern s32 fn_80194654(void *, s32, s32, s32, s32);
extern void fn_8001CE24(void);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void fn_800ACE88(void *);
extern void fn_800B14A0(s32);
extern void fn_8015CD34(void);
extern void fn_8015D1C4(void);
extern void fn_800ACDE8(void *, f32, f32);
extern void fn_8015CD98(void);
extern void fn_80169B04(s32);
extern s32 fn_8015CA04(void *);
extern void fn_80177C48(void);
extern void fn_80177DE8(s32, s32);
extern void fn_80177E2C(s32, s32);
extern void fn_80177EC8(s32, f32, f32, f32);
extern void fn_80177EF0(s32, f32, f32, f32);
extern void fn_80177E7C(s32, f32, f32, f32);
extern void fn_80177F18(s32, s32);
extern void fn_80177F38(f32, f32, f32);

void fn_10_12B4(u8 *arg0) {
    u8 sp98[0x40];
    u8 sp58[0x40];
    u8 sp18[0x40];
    u8 sp8[0x10];
    u8 *base = (u8 *) &lbl_10_data_0;
    u8 *tab;
    u8 *p;
    void *temp_r3_2;
    s32 temp_r3;
    s32 temp_r4;
    u32 var_r4;
    u32 i;
    u32 temp_r0;
    u32 var_r29;
    f32 *a840;
    f32 *a8a0;
    s32 j;

    switch (M2C_FIELD(arg0, s32 *, 0x34)) {
    case 0:
        if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
            return;
        }
        lbl_80385AF4 = 0x1E;
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        p = arg0;
        i = 0;
        while (i < M2C_FIELD(arg0, u32 *, 0x124)) {
            temp_r3 = fn_800AC9F8(*((void **) (p + 0x130)));
            M2C_FIELD(lbl_10_bss_0, s32 *, 0x128) = temp_r3;
            if (temp_r3 >= 0) {
                break;
            }
            p += 4;
            i += 1;
        }
        if (i < M2C_FIELD(arg0, u32 *, 0x124)) {
            temp_r3 = fn_800AC9F8(((void **) (arg0 + 0x130))[M2C_FIELD(arg0, u32 *, 0x120)]);
            temp_r0 = (u32) (temp_r3 != -1);
            M2C_FIELD(arg0, s8 *, 0x7C) = (s8) temp_r0;
            fn_800B0F00((s32) (s8) temp_r0);
            fn_800714F8();
            fn_80071E58();
            fn_80071724(M2C_FIELD(arg0, s32 *, 0x128));

            temp_r3_2 = fn_8003D1D4(&lbl_802B2900, 0, -1, 0x400);
            if (temp_r3_2 != NULL) {
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
                fn_8008D8A8(temp_r3_2, M2C_FIELD(lbl_10_bss_0, s32 *, 0x128));
                fn_80073084(temp_r3_2, M2C_FIELD(lbl_10_bss_0, s32 *, 0x128));
            } else {
                temp_r3_2 = NULL;
            }
            M2C_FIELD(arg0, void **, 0x3C) = temp_r3_2;

            temp_r3_2 = fn_8003D1D4(&lbl_802B2900, 0, -1, 0x400);
            if (temp_r3_2 != NULL) {
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
                fn_80072F98(temp_r3_2, M2C_FIELD(lbl_10_bss_0, s32 *, 0x128));
            } else {
                temp_r3_2 = NULL;
            }
            M2C_FIELD(arg0, void **, 0x40) = temp_r3_2;

            if (M2C_FIELD(lbl_10_bss_0, s32 *, 0x128) == 1) {
                M2C_FIELD(&lbl_802BD0A0, s16 *, 0) = 0x800;
                lbl_80385E2C = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 2) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 4) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 6) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 8) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 0xA) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 0xC) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 0xE) = 0x800;
            }
        }

        temp_r3_2 = fn_8003D1D4(&lbl_802B2900, 0, -1, 0x400);
        if (temp_r3_2 != NULL) {
            fn_8003E968(temp_r3_2, 0);
        } else {
            temp_r3_2 = NULL;
        }
        M2C_FIELD(arg0, void **, 0x44) = temp_r3_2;

        lbl_80385B10 = (u32) M2C_FIELD(arg0, void **, 0x44);
        lbl_80385B14 = 0;

        temp_r3_2 = fn_8003D1D4(&lbl_802B2900, 0, -1, 0x400);
        if (temp_r3_2 != NULL) {
            fn_800F4F34();
            fn_800D35D0(temp_r3_2, 0x2710, 1);
            fn_800D134C(fn_800D35B8(), (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
            tab = base + 0x38;
            tab += (s8) M2C_FIELD(lbl_10_bss_0, u8 *, 0x8A) << 6;
            if ((s8) tab[3] != 0) {
                fn_800A16BC(temp_r3_2);
            }
        } else {
            temp_r3_2 = NULL;
        }
        M2C_FIELD(arg0, void **, 0x48) = temp_r3_2;
        return;

    case 1:
        tab = base + 0x38;
        while ((M2C_FIELD(arg0, u32 *, 0x120) < M2C_FIELD(arg0, u32 *, 0x124))
               && ((s8) *(tab + (((s8) M2C_FIELD(arg0, u8 *, 0x8A) << 6) + M2C_FIELD(arg0, u32 *, 0x120) + 0x10)) != 0)) {
            ++M2C_FIELD(arg0, u32 *, 0x120);
        }
        if (M2C_FIELD(arg0, u32 *, 0x250) & 0x100) {
            fn_801F7320(sp98, &lbl_10_rodata_4B0, arg0 + 0x258, M2C_FIELD(arg0, u32 *, 0x120) + 1);
            fn_80194654(sp98, 0, 0, 0, 0);
        }
        fn_8001CE24();
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        /* fallthrough */

    default:
        if (M2C_FIELD(&lbl_8029A8B0, u32 *, 0x10) & 0x400) {
            fn_8003CE84(&lbl_802B2900, arg0);
            fn_8003CFD0(&lbl_802B2900, arg0);
            return;
        }
        temp_r4 = M2C_FIELD(arg0, s32 *, 0x250);
        if (temp_r4 & 0x100) {
            if (M2C_FIELD(arg0, s32 *, 0xA4) != -1) {
                if (M2C_FIELD(arg0, s8 *, 0x8D) > 1) {
                    fn_801F7320(sp8, &lbl_10_rodata_4C8,
                                (temp_r4 & 0x200) ? &lbl_10_rodata_4B8 : &lbl_10_rodata_4C0,
                                M2C_FIELD(arg0, s32 *, 0xA4) / (0x3C / lbl_80385AF4),
                                M2C_FIELD(arg0, s8 *, 0x8D) * M2C_FIELD(arg0, s8 *, 0x8D) - 1);
                } else {
                    fn_801F7320(sp8, &lbl_10_rodata_4DC,
                                (temp_r4 & 0x200) ? &lbl_10_rodata_4B8 : &lbl_10_rodata_4C0,
                                M2C_FIELD(arg0, s32 *, 0xA4) / (0x3C / lbl_80385AF4));
                }
                fn_801F75F0(&lbl_10_rodata_4EC,
                            M2C_FIELD(arg0, s32 *, 0xB4),
                            M2C_FIELD(arg0, s32 *, 0xA4) / (0x3C / lbl_80385AF4),
                            M2C_FIELD(arg0, s32 *, 0x254),
                            sp8);
                fn_8015CA04(sp8);
                fn_801F7320(sp58, &lbl_10_rodata_4B0, arg0 + 0x258, M2C_FIELD(arg0, u32 *, 0x120) + 1);
                fn_80194654(sp58, 0, 0, 0, 0);
            } else {
                if ((M2C_FIELD(arg0, f32 *, 0xA8) > lbl_10_rodata_38C)
                    || (M2C_FIELD(arg0, s32 *, 0x254) != 0)) {
                    if (M2C_FIELD(arg0, s8 *, 0x8D) <= 1) {
                        fn_801F7320(sp8, &lbl_10_rodata_4DC,
                                    (temp_r4 & 0x200) ? &lbl_10_rodata_4B8 : &lbl_10_rodata_4C0,
                                    M2C_FIELD(arg0, s32 *, 0xB4) - 1);
                    } else if (M2C_FIELD(arg0, s32 *, 0x254) <= 0) {
                        fn_801F7320(sp8, &lbl_10_rodata_4C8,
                                    (temp_r4 & 0x200) ? &lbl_10_rodata_4B8 : &lbl_10_rodata_4C0,
                                    M2C_FIELD(arg0, s32 *, 0xB4) - 1,
                                    M2C_FIELD(arg0, s8 *, 0x8D) * M2C_FIELD(arg0, s8 *, 0x8D) - 1);
                    } else {
                        fn_801F7320(sp8, &lbl_10_rodata_4C8,
                                    (temp_r4 & 0x200) ? &lbl_10_rodata_4B8 : &lbl_10_rodata_4C0,
                                    M2C_FIELD(arg0, s32 *, 0xB4),
                                    M2C_FIELD(arg0, s32 *, 0x254) - 1);
                    }
                    fn_801F75F0(&lbl_10_rodata_51C,
                                M2C_FIELD(arg0, s32 *, 0xB4),
                                M2C_FIELD(((void **) (arg0 + 0x130))[M2C_FIELD(arg0, u32 *, 0x120)], u32 *, 0x14) / (0x3C / lbl_80385AF4),
                                M2C_FIELD(arg0, s32 *, 0x254),
                                sp8,
                                fn_8015CA04(sp8));
                }
            }
        }
        if ((M2C_FIELD(arg0, f32 *, 0xA8) == lbl_10_rodata_38C)
            && (M2C_FIELD(arg0, s32 *, 0x254) == 0)) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x77) != 0) {
                fn_8003CE84(&lbl_802B2900, arg0);
                fn_8003CFD0(&lbl_802B2900, arg0);
                return;
            }
            fn_800ACE88(((void **) (arg0 + 0x130))[M2C_FIELD(arg0, u32 *, 0x120)]);
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x77) == 0) {
            temp_r3 = fn_800AC9F8(((void **) (arg0 + 0x130))[M2C_FIELD(arg0, u32 *, 0x120)]);
            temp_r0 = (u32) (temp_r3 != -1);
            M2C_FIELD(arg0, s8 *, 0x7C) = (s8) temp_r0;
            fn_800B0F00((s32) (s8) temp_r0);
            fn_800B14A0(M2C_FIELD(arg0, s32 *, 0x254));
            fn_8015CD34();
            fn_8015D1C4();
            fn_800ACDE8(((void **) (arg0 + 0x130))[M2C_FIELD(arg0, u32 *, 0x120)],
                        M2C_FIELD(arg0, f32 *, 0xA8), M2C_FIELD(arg0, f32 *, 0xB0));
            fn_8015CD98();
        }
        if (M2C_FIELD(arg0, u32 *, 0x250) & 0x100) {
            temp_r4 = (s32) (M2C_FIELD(arg0, s32 *, 0x254) + 1);
            M2C_FIELD(arg0, s32 *, 0x254) = temp_r4;
            if (temp_r4 >= M2C_FIELD(arg0, s8 *, 0x8D) * M2C_FIELD(arg0, s8 *, 0x8D)) {
                M2C_FIELD(arg0, s32 *, 0x254) = 0;
                M2C_FIELD(arg0, f32 *, 0xB0) = (f32) (M2C_FIELD(arg0, f32 *, 0xB0) + lbl_80385B00);
                M2C_FIELD(arg0, f32 *, 0xA8) = (f32) (M2C_FIELD(arg0, f32 *, 0xA8) + lbl_80385B00);
                M2C_FIELD(arg0, s32 *, 0xB4) = (s32) (M2C_FIELD(arg0, s32 *, 0xB4) + 1);
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x254) = 0;
            M2C_FIELD(arg0, f32 *, 0xB0) = (f32) (M2C_FIELD(arg0, f32 *, 0xB0) + lbl_80385B00);
            M2C_FIELD(arg0, f32 *, 0xA8) = (f32) (M2C_FIELD(arg0, f32 *, 0xA8) + lbl_80385B00);
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x77) == 0) {
            if (!(M2C_FIELD(&lbl_8029A8B0, u32 *, 0x10) & 0x800)) {
                var_r4 = 0x2711;
                temp_r0 = M2C_FIELD(((void **) (arg0 + 0x130))[M2C_FIELD(arg0, u32 *, 0x120)], u32 *, 0x14);
                if (temp_r0 <= 0x2711U) {
                    var_r4 = temp_r0;
                }
                if (!(M2C_FIELD(arg0, f32 *, 0xA8) >= (f32) var_r4)) {
                    goto set_minus1;
                }
            }
            tab = base + 0x38;
            while (1) {
                var_r29 = M2C_FIELD(arg0, u32 *, 0x120) + 1;
                M2C_FIELD(arg0, u32 *, 0x120) = var_r29;
                if (!(var_r29 < M2C_FIELD(arg0, u32 *, 0x124))) {
                    break;
                }
                if ((s8) *(tab + (((s8) M2C_FIELD(arg0, u8 *, 0x8A) << 6) + M2C_FIELD(arg0, u32 *, 0x120) + 0x10)) == 0) {
                    break;
                }
            }
            M2C_FIELD(arg0, u32 *, 0x120);
            if (M2C_FIELD(&lbl_8029A8B0, u32 *, 0x10) & 0x800) {
                fn_801F7320(sp18, &lbl_10_rodata_4B0, arg0 + 0x258, var_r29 + 1);
                fn_80194654(sp18, 0, 0, 0, 0);
                M2C_FIELD(arg0, s32 *, 0xA4) = 0;
            } else {
                M2C_FIELD(arg0, s32 *, 0xA4) = (s32) (M2C_FIELD(arg0, f32 *, 0xA8) - lbl_80385B00);
            }
            if (M2C_FIELD(arg0, u32 *, 0x120) >= M2C_FIELD(arg0, u32 *, 0x124)) {
                M2C_FIELD(arg0, u8 *, 0x77) = 1;
                if (M2C_FIELD(arg0, u32 *, 0x250) & 0x400) {
                    f32 z = lbl_10_rodata_38C;
                    M2C_FIELD(arg0, f32 *, 0xB0) = z;
                    M2C_FIELD(arg0, f32 *, 0xA8) = z;
                    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
                    lbl_80385DE4 = 0;
                    M2C_FIELD(arg0, s32 *, 0x98) = 0;
                    fn_80169B04(0);
                }
            } else {
                f32 z = lbl_10_rodata_38C;
                M2C_FIELD(arg0, f32 *, 0xB0) = z;
                M2C_FIELD(arg0, f32 *, 0xA8) = z;
                M2C_FIELD(arg0, s32 *, 0xB4) = 0;
                lbl_80385DE4 = 0;
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                fn_80169B04(0);
            }

            {
            f32 c38c = lbl_10_rodata_38C;
            f32 c42c = lbl_10_rodata_42C;
            f32 c430 = lbl_10_rodata_430;
            f32 c434 = lbl_10_rodata_434;
            f32 *s840;
            f32 *s8a0;
            s840 = (f32 *) (base + 0x840);
            s8a0 = (f32 *) (base + 0x8A0);
            s840[0] = c38c;
            s840[1] = c38c;
            s840[2] = c430;
            s840[3] = c38c;
            s840[4] = c38c;
            s840[5] = c42c;
            s840[6] = c38c;
            s840[7] = c38c;
            s840[8] = c38c;
            s840[9] = c38c;
            s840[10] = c430;
            s840[11] = c38c;
            s8a0[0] = c42c;
            s8a0[1] = c42c;
            s8a0[2] = c42c;
            s8a0[3] = c38c;
            s8a0[4] = c38c;
            s8a0[5] = c38c;
            s8a0[6] = c38c;
            s8a0[7] = c38c;
            s8a0[8] = c434;
            s8a0[9] = c434;
            s8a0[10] = c434;
            s8a0[11] = c38c;
            fn_80177C48();
            for (j = 0; j < 8; j++) {
                fn_80177DE8(j, 0);
            }
            a840 = (f32 *) (base + 0x840);
            a8a0 = (f32 *) (base + 0x8A0);
            for (j = 0; j < 2; j++) {
                fn_80177E2C(j, 1);
                fn_80177EC8(j, a8a0[j * 4], a8a0[j * 4 + 1], a8a0[j * 4 + 2]);
                fn_80177EF0(j, a8a0[j * 4], a8a0[j * 4 + 1], a8a0[j * 4 + 2]);
                fn_80177E7C(j, a840[j * 4], a840[j * 4 + 1], a840[j * 4 + 2]);
                fn_80177F18(j, 4);
                fn_80177DE8(j, 1);
            }
            fn_80177F38(lbl_10_rodata_434, lbl_10_rodata_434, lbl_10_rodata_434);
            }
            goto block_done2;
set_minus1:
            M2C_FIELD(arg0, s32 *, 0xA4) = -1;
        }
block_done2:
        if (!(M2C_FIELD(arg0, u32 *, 0x250) & 0x400)
            && ((s8) M2C_FIELD(arg0, u8 *, 0x77) != 0)) {
            f32 z = lbl_10_rodata_38C;
            M2C_FIELD(arg0, f32 *, 0xA8) = z;
            M2C_FIELD(arg0, f32 *, 0xB0) = z;
            M2C_FIELD(arg0, s32 *, 0xC4) = -1;
            M2C_FIELD(arg0, s32 *, 0xC8) = (s32) (M2C_FIELD(arg0, s32 *, 0xC4) + 1);
            M2C_FIELD(arg0, s32 *, 0xD0) = 0;
            M2C_FIELD(arg0, s32 *, 0xCC) = 0;
            M2C_FIELD(arg0, u32 *, 0x120) = 0;
            M2C_FIELD(arg0, u8 *, 0x77) = 0;
            M2C_FIELD(arg0, s32 *, 0x34) = 1;
        }
        break;
    }
}
