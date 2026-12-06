#include "types.h"

extern u8 lbl_802A2E54[];
extern u8 lbl_802A2B60[];
extern u8 lbl_8029E460[];
extern u8 lbl_802995E0[];
extern u8 lbl_7_data_18C[];
extern const f32 lbl_7_rodata_184;

extern u8 *fn_8001CAB4(s32);

void fn_7_3CF8(u8 *arg) {
    /* per-player views of the shared status block */
    u8 *base;
    u8 *p;      /* player record, stride 0x74 */
    u8 *p4;     /* stride 4 */
    u8 *q;      /* stride 2 */
    u8 *cnt;    /* stride 1 */
    u8 *ap;     /* arg, stride 4 */
    u8 *crew;   /* arg, stride 0x3C */
    u8 *o;
    s32 *v;
    f32 *rate;
    u8 *flag;
    u8 *e;
    u8 *ff;
    /* stat field pointers used by the accumulation switch */
    u16 *w5E;
    u16 *w96;
    u16 *w2E;
    u16 *w32;
    u16 *w30;
    u16 *w34;
    u16 *w3E;
    u16 *w40;
    u16 *w3C;
    u16 *w46;
    u16 *w42;
    u16 *w4A;
    u16 *w38;
    u16 *w3A;
    u16 *w36;
    u16 *w4C;
    u16 *w44;
    u16 *w4E;
    u16 *w52;
    u16 *w50;
    u16 *w54;
    u16 *w56;
    u16 *w5A;
    u16 *w58;
    u16 *w60;
    u16 *w64;
    u16 *w62;
    u16 *w66;
    u16 *w68;
    u16 *w6C;
    u16 *w6A;
    u16 *w6E;
    u16 *w5C;
    u16 *w70;
    u16 *w72;
    u16 *w74;
    u16 *w78;
    u16 *w76;
    u16 *w7A;
    u16 *w84;
    u16 *w86;
    u16 *w88;
    u16 *w8A;
    u16 *w8C;
    u16 *w8E;
    u16 *w90;
    u16 *w92;
    u16 *w94;
    f32 *w98;
    /* stat field pointers used by the unlock table scan */
    u16 *z30;
    u16 *z32;
    u16 *z34;
    u16 *z50;
    u16 *z52;
    u16 *z54;
    u16 *z56;
    u16 *z5C;
    u16 *z5E;
    u16 *z62;
    u16 *z64;
    u16 *z66;
    u16 *z68;
    u16 *z6E;
    u16 *z70;
    u16 *z76;
    u16 *z78;
    f32 f;
    s32 n;
    s32 i;
    u32 j;
    s32 k;
    s32 player;
    u8 bit;

    base = lbl_802A2E54;
    p = base;
    q = base;
    cnt = base;
    p4 = base;
    ap = arg;
    crew = arg;
    *(s32 *)(lbl_8029E460 + 0xD8) += 1;
    for (player = 0; player < 4; player++) {
        bit = 1 << player;
        if (*(u8 *)(lbl_802A2B60 + 0x152) & bit) {
            o = (u8 *)fn_8001CAB4(*(s32 *)(ap + 0xF0));
            *(s32 *)(o + 0x74) += 1;
            *(s32 *)(o + 0x70) = (s32)((f32)*(s32 *)(o + 0x70) + *(f32 *)(p4 + 0x18));
            for (k = 0; k < 4; k++) {
                if (player != k && (*(u8 *)(lbl_802A2B60 + 0x152) & (1 << k)))
                    *(s32 *)(o + 0x78 + *(s32 *)(arg + 0xF0 + k * 4) * 4) += *(u16 *)(p + 0x7C + k * 2);
            }
            v = (s32 *)(o + 0xF0);
            rate = (f32 *)(p4 + 0x18);
            flag = (u8 *)(lbl_802A2E54 + player + 0x10);
            w5E = (u16 *)(p + 0x5E);
            w96 = (u16 *)(p + 0x96);
            w2E = (u16 *)(p + 0x2E);
            w32 = (u16 *)(p + 0x32);
            w30 = (u16 *)(p + 0x30);
            w34 = (u16 *)(p + 0x34);
            w3E = (u16 *)(p + 0x3E);
            w40 = (u16 *)(p + 0x40);
            w3C = (u16 *)(p + 0x3C);
            w46 = (u16 *)(p + 0x46);
            w42 = (u16 *)(p + 0x42);
            w4A = (u16 *)(p + 0x4A);
            w38 = (u16 *)(p + 0x38);
            w3A = (u16 *)(p + 0x3A);
            w36 = (u16 *)(p + 0x36);
            w4C = (u16 *)(p + 0x4C);
            w44 = (u16 *)(p + 0x44);
            w4E = (u16 *)(p + 0x4E);
            w52 = (u16 *)(p + 0x52);
            w50 = (u16 *)(p + 0x50);
            w54 = (u16 *)(p + 0x54);
            w56 = (u16 *)(p + 0x56);
            w5A = (u16 *)(p + 0x5A);
            w58 = (u16 *)(p + 0x58);
            w60 = (u16 *)(p + 0x60);
            w64 = (u16 *)(p + 0x64);
            w62 = (u16 *)(p + 0x62);
            w66 = (u16 *)(p + 0x66);
            w68 = (u16 *)(p + 0x68);
            w6C = (u16 *)(p + 0x6C);
            w6A = (u16 *)(p + 0x6A);
            w6E = (u16 *)(p + 0x6E);
            w5C = (u16 *)(p + 0x5C);
            w70 = (u16 *)(p + 0x70);
            w72 = (u16 *)(p + 0x72);
            w74 = (u16 *)(p + 0x74);
            w78 = (u16 *)(p + 0x78);
            w76 = (u16 *)(p + 0x76);
            w7A = (u16 *)(p + 0x7A);
            w84 = (u16 *)(p + 0x84);
            w86 = (u16 *)(p + 0x86);
            w88 = (u16 *)(p + 0x88);
            w8A = (u16 *)(p + 0x8A);
            w8C = (u16 *)(p + 0x8C);
            w8E = (u16 *)(p + 0x8E);
            w90 = (u16 *)(p + 0x90);
            w92 = (u16 *)(p + 0x92);
            w94 = (u16 *)(p + 0x94);
            w98 = (f32 *)(p + 0x98);
            for (i = 0; i < 0x31; i++) {
                switch (i) {
                case 0:
                    f = *(f32 *)&v[i] + *rate;
                    *(f32 *)&v[i] = f;
                    if (f > lbl_7_rodata_184)
                        *(f32 *)&v[i] = lbl_7_rodata_184;
                    break;
                case 1:
                    n = v[i] + 1;
                    v[i] = n;
                    if (n > 0x98967F)
                        v[i] = 0x98967F;
                    break;
                case 2:
                    if (*flag == 0) {
                        n = v[i] + 1;
                        v[i] = n;
                        if (n > 0x98967F)
                            v[i] = 0x98967F;
                    }
                    break;
                case 3:
                    v[i] += *w96;
                    break;
                case 4:
                    if (*(s8 *)(crew + 0x121) == 0)
                        v[i] += 1;
                    break;
                case 5:
                    if (*(s8 *)(crew + 0x121) == 1)
                        v[i] += 1;
                    break;
                case 6:
                    if (*(s8 *)(crew + 0x121) == 2)
                        v[i] += 1;
                    break;
                case 7:
                    if (*(s8 *)(crew + 0x121) == 3)
                        v[i] += 1;
                    break;
                case 8:
                    if (*(s8 *)(crew + 0x121) == 4)
                        v[i] += 1;
                    break;
                case 9:
                    if (*(s8 *)(crew + 0x121) == 5)
                        v[i] += 1;
                    break;
                case 10:
                    for (k = 0; k < 4; k++)
                        if (player != k)
                            v[i] += *(u16 *)(p + 0x7C + k * 2);
                    break;
                case 11:
                    for (k = 0; k < 4; k++)
                        if (player != k)
                            v[i] += *(u16 *)(q + 0x7C + k * 0x74);
                    break;
                case 13:
                    v[i] += *w2E;
                    break;
                case 14:
                    v[i] += *w30 + *w32 + *w34;
                    break;
                case 15:
                    v[i] += *w3E;
                    break;
                case 16:
                    v[i] += *w40;
                    break;
                case 17:
                    v[i] += *w3C;
                    break;
                case 18:
                    v[i] += *w46;
                    break;
                case 19:
                    v[i] += *w42;
                    break;
                case 20:
                    v[i] += *w4A;
                    break;
                case 21:
                    v[i] += *w38;
                    break;
                case 22:
                    v[i] += *w3A;
                    break;
                case 23:
                    v[i] += *w36;
                    break;
                case 24:
                    v[i] += *w4C;
                    break;
                case 25:
                    v[i] += *w44;
                    break;
                case 26:
                    v[i] += *w4E;
                    break;
                case 27:
                    v[i] += *w50 + *w52 + *w54 + *w56;
                    break;
                case 28:
                    v[i] += *w5A + *w58;
                    break;
                case 29:
                    v[i] += *w60;
                    break;
                case 30:
                    v[i] += *w62 + *w64 + *w66 + *w68;
                    break;
                case 31:
                    v[i] += *w6C + *w6A;
                    break;
                case 32:
                    v[i] += *w6E + *w5C;
                    break;
                case 33:
                    v[i] += *w70 + *w5E;
                    break;
                case 34:
                    v[i] += *w72;
                    break;
                case 35:
                    v[i] += *w74;
                    break;
                case 36:
                    v[i] += *w78 + *w76;
                    break;
                case 37:
                    v[i] += *w7A;
                    break;
                case 39:
                    v[i] += *w84;
                    break;
                case 40:
                    v[i] += *w86;
                    break;
                case 41:
                    v[i] += *w88;
                    break;
                case 42:
                    v[i] += *w8A;
                    break;
                case 43:
                    v[i] += *w8C;
                    break;
                case 44:
                    v[i] += *w8E;
                    break;
                case 45:
                    v[i] += *w90;
                    break;
                case 46:
                    v[i] += *w92;
                    break;
                case 47:
                    v[i] += *w94;
                    break;
                case 48:
                    *(f32 *)&v[i] += *w98;
                    break;
                }
            }
            z30 = (u16 *)(p + 0x30);
            z32 = (u16 *)(p + 0x32);
            z34 = (u16 *)(p + 0x34);
            z50 = (u16 *)(p + 0x50);
            z52 = (u16 *)(p + 0x52);
            z54 = (u16 *)(p + 0x54);
            z56 = (u16 *)(p + 0x56);
            z62 = (u16 *)(p + 0x62);
            z64 = (u16 *)(p + 0x64);
            z66 = (u16 *)(p + 0x66);
            z68 = (u16 *)(p + 0x68);
            z5C = (u16 *)(p + 0x5C);
            z6E = (u16 *)(p + 0x6E);
            z5E = (u16 *)(p + 0x5E);
            z70 = (u16 *)(p + 0x70);
            z76 = (u16 *)(p + 0x76);
            z78 = (u16 *)(p + 0x78);
            ff = lbl_7_data_18C;
            e = ff;
            for (j = 0; j < 0x4C; j++, e += 3, ff += 3) {
                switch (*(s8 *)e) {
                case 5: {
                    u8 t = *(u8 *)(e + 1);
                    switch ((s8)t) {
                    case 1:
                        if (*z30 != 0 || *z32 != 0 || *z34 != 0) {
                            e[2] |= bit;
                            ff[-1] |= bit;
                        }
                        break;
                    case 19:
                        if (*z50 != 0 || *z52 != 0 || *z54 != 0 || *z56 != 0) {
                            e[2] |= bit;
                            ff[-1] |= bit;
                        }
                        break;
                    case 28:
                        if (*z62 != 0 || *z64 != 0 || *z66 != 0 || *z68 != 0) {
                            e[2] |= bit;
                            ff[-1] |= bit;
                        }
                        break;
                    case 23:
                        if (*z5C != 0 || *z6E != 0) {
                            e[2] |= bit;
                            ff[-1] |= bit;
                        }
                        break;
                    case 24:
                        if (*z5E != 0 || *z70 != 0) {
                            e[2] |= bit;
                            ff[-1] |= bit;
                        }
                        break;
                    case 36:
                        if (*z76 != 0 || *z78 != 0) {
                            e[2] |= bit;
                            ff[-1] |= bit;
                        }
                        break;
                    default:
                        if (*(u16 *)(p + 0x2E + (s8)t * 2) != 0) {
                            e[2] |= bit;
                            ff[-1] |= bit;
                        }
                        break;
                    }
                    break;
                }
                case 4:
                    if (*(u16 *)(p + 0x84 + *(s8 *)(e + 1) * 2) != 0) {
                        e[2] |= bit;
                        ff[-1] |= bit;
                    }
                    break;
                case 2:
                    if (*(s8 *)(e + 1) != 1) {
                        e[2] |= bit;
                        ff[-1] |= bit;
                    } else if (*(s8 *)(lbl_802995E0 + 6) == 7) {
                        e[2] |= bit;
                        ff[-1] |= bit;
                    }
                    break;
                case 3:
                    e[2] |= bit;
                    ff[-1] |= bit;
                    break;
                case 0:
                    e[2] |= bit;
                    break;
                }
            }
        }
        p += 0x74;
        q += 2;
        cnt += 1;
        p4 += 4;
        ap += 4;
        crew += 0x3C;
    }
}
