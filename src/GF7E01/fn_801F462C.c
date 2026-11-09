#include "types.h"

typedef struct {
    u8 sign;
    u8 pad;
    s16 exp;
    u8 len;
    u8 dig[0x25];
} Dec;

extern u8 lbl_8021CA30[];
extern void fn_801F5DB0(Dec *d, Dec *a, Dec *b);
void fn_801F462C(Dec *d, s32 n) {
    Dec local;
    Dec tmp;
    s32 i;
    s8 *q;
    s8 c;
    s8 *s;
    u8 *t;
    u8 *u;

    switch (n) {
    case -64:
            d->exp = -20;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0x25];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_0;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_0;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_0:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -53:
            d->exp = -16;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0x53];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_1;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_1;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_1:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -32:
            d->exp = -10;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0x7a];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_2;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_2;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_2:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -16:
            d->exp = -5;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0x92];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_3;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_3;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_3:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -8:
            d->exp = -3;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0x9f];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_4;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_4;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_4:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -7:
            d->exp = -3;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xa6];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_5;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_5;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_5:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -6:
            d->exp = -2;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xac];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_6;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_6;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_6:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -5:
            d->exp = -2;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xb2];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_7;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_7;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_7:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -4:
            d->exp = -2;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xb7];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_8;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_8;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_8:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -3:
            d->exp = -1;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xbb];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_9;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_9;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_9:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -2:
            d->exp = -1;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xbf];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_10;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_10;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_10:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case -1:
            d->exp = -1;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xc2];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_11;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_11;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_11:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 0:
            d->exp = 0;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xc4];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_12;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_12;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_12:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 1:
            d->exp = 0;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xc6];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_13;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_13;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_13:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 2:
            d->exp = 0;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xc8];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_14;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_14;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_14:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 3:
            d->exp = 0;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xca];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_15;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_15;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_15:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 4:
            d->exp = 1;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xcc];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_16;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_16;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_16:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 5:
            d->exp = 1;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xcf];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_17;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_17;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_17:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 6:
            d->exp = 1;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xd2];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_18;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_18;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_18:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 7:
            d->exp = 2;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xd5];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_19;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_19;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_19:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    case 8:
            d->exp = 2;
            d->sign = i = 0;
            q = (s8 *)&lbl_8021CA30[0xd9];
            while (i < 0x24 && *q)
                d->dig[i++] = (u8)(*q++ - 0x30);
            d->len = i;
            c = *q;
            if (c != 0 && c >= 5) {
                if (c > 5) goto rnd_20;
                for (s = q + 1; *s; s++) {
                    if (*s != 0x30) goto rnd_20;
                }
                if ((d->dig[i - 1] & 1) == 0) break;
            rnd_20:
                u = &d->dig[0];
                t = u + (d->len - 1);
                for (;;) {
                    if (*t < 9) { *t = *t + 1; break; }
                    if (t == u) { *t = 1; d->exp = d->exp + 1; break; }
                    *t = 0;
                    t--;
                }
            }
        break;
    default:
        fn_801F462C(&local, n / 2);
        fn_801F5DB0(d, &local, &local);
        if (n & 1) {
            tmp = *d;
            if (n > 0) {
            {
                local.exp = 0;
                local.sign = i = 0;
                q = (s8 *)&lbl_8021CA30[0xc6];
                while (i < 0x24 && *q)
                    local.dig[i++] = (u8)(*q++ - 0x30);
                local.len = i;
                c = *q;
                if (c != 0 && c >= 5) {
                    if (c > 5) goto rnd_d0;
                    for (s = q + 1; *s; s++) {
                        if (*s != 0x30) goto rnd_d0;
                    }
                    if ((local.dig[i - 1] & 1) == 0) break;
                rnd_d0:
                    u = &local.dig[0];
                    t = u + (local.len - 1);
                    for (;;) {
                        if (*t < 9) { *t = *t + 1; break; }
                        if (t == u) { *t = 1; local.exp = local.exp + 1; break; }
                        *t = 0;
                        t--;
                    }
                }
            } while (0);
            } else {
            {
                local.exp = -1;
                local.sign = i = 0;
                q = (s8 *)&lbl_8021CA30[0xc2];
                while (i < 0x24 && *q)
                    local.dig[i++] = (u8)(*q++ - 0x30);
                local.len = i;
                c = *q;
                if (c != 0 && c >= 5) {
                    if (c > 5) goto rnd_d1;
                    for (s = q + 1; *s; s++) {
                        if (*s != 0x30) goto rnd_d1;
                    }
                    if ((local.dig[i - 1] & 1) == 0) break;
                rnd_d1:
                    u = &local.dig[0];
                    t = u + (local.len - 1);
                    for (;;) {
                        if (*t < 9) { *t = *t + 1; break; }
                        if (t == u) { *t = 1; local.exp = local.exp + 1; break; }
                        *t = 0;
                        t--;
                    }
                }
            } while (0);
            }
            fn_801F5DB0(d, &tmp, &local);
        }
        break;
    }
}
