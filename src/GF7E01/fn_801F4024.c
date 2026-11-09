typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    u16 f0;
    s16 f2;
    u8 len;
    u8 d[37];
} Buf;

void fn_801F4024(Buf *a, const Buf *b, Buf *c)
{
    u8 *p, *q, *r, *end, *t, *u, *s, *ep, *cd;
    int n, m, i, flag, diff, x, y, d, qoff;
    u8 d8;

    *a = *b;
    if (c->d[0] == 0) {
        return;
    }

    x = a->len;
    y = c->len;
    n = x;
    if ((int)a->len < (int)c->len) {
        n = y;
    }
    d = a->f2 - c->f2;
    n += d;
    if (n > 0x24) {
        n = 0x24;
    }

    while (a->len < n) {
        a->d[a->len++] = 0;
    }

    p = a->d;
    end = p + n;
    m = c->len + d;
    if (m < n) {
        end = p + m;
    }

    cd = c->d;
    q = cd + ((end - p) - d);
    r = q;

    while (end > p && r > cd) {
        end--;
        r--;
        if (*end < *r) {
            t = end - 1;
            while (*t == 0) {
                t--;
            }
            for (; t != end; t++) {
                *t -= 1;
                t[1] += 10;
            }
        }
        *end -= *r;
    }

    qoff = q - cd;
    if (qoff < c->len) {
        flag = 0;
        if (*q < 5) {
            flag = 1;
        } else if (*q == 5) {
            for (s = q + 1; s < c->d + c->len; s++) {
                if (*s != 0) {
                    goto done;
                }
            }
            end = p + qoff + d - 1;
            if (*end & 1) {
                flag = 1;
            }
        }
        if (flag) {
            if (*end < 1) {
                for (u = end - 1; *u == 0; u--) {
                }
                for (; u != end; u++) {
                    *u -= 1;
                    u[1] += 10;
                }
            }
            *end -= 1;
        }
    }

done:
    end = p;
    while (*end == 0) {
        end++;
    }
    if (end <= p) {
        goto tail;
    }
    diff = end - p;
    d8 = (u8)diff;
    a->f2 -= d8;
    ep = p + a->len;
    while (end < ep) {
        *p++ = *end++;
    }
    a->len -= d8;

tail:
    ep = a->d;
    t = ep + a->len;
    while (t > ep) {
        t--;
        if (*t != 0) {
            break;
        }
    }
    a->len = (t - ep) + 1;
}
