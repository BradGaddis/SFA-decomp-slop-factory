#ifndef VARIANT
#define VARIANT 4
#endif
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;

extern s8 lbl_12_bss_44[];
extern const s8 lbl_12_data_BE8[];
extern s32 fn_80015AFC(s32);

void fn_12_1D0D8(void * __restrict arg0) {
    void *self = arg0;
    s8 *state = (s8 *)self;
#if VARIANT == 1
    s8 *p;
    s8 *out = lbl_12_bss_44;
#elif VARIANT == 2
    s8 *out;
    s8 *p;
    p = out = lbl_12_bss_44;
    *((s32 *) &out) = lbl_12_bss_44;
#elif VARIANT == 3
    s8 *cursor = lbl_12_bss_44;
    s8 *out;
#elif VARIANT == 4
    s8 *p;
    s8 *out = &lbl_12_bss_44[4];
#elif VARIANT == 5
    u8 *p;
    u8 *out = lbl_12_bss_44;
    s8 *cursor = lbl_12_bss_44;
    s8 *out;
#endif
    s32 count = 0;
    s32 row;
    s32 col;
    s32 off;
    s32 rnd;
    s32 pick;
    s32 pc;
    s32 pr;
    s8 *obj;
    const s8 *e;
    s32 k;
    s32 x;
    s32 y;
    s32 o2;

    for (row = 0; row < 6; row++) {
#if VARIANT == 3
        out = cursor;
#else
        p = (void *)out;
#endif
        for (col = 0; col < 7; col++) {
            off = row * 0x70 + col * 0x10 + 8;
            if (state[off] == 2) {
#if VARIANT == 3
                out[8] = (s8)col;
                count++;
                out[1] = (s8)row;
                out += 2;
                cursor += 2;
#else
                p[0] = (s8)col;
                count++;
                p[1] = (s8)row;
                p += 2;
                out += 2;
#endif
#if VARIANT == 3
                if (count == 16) {
                    col = 7;
                    row = 6;
                }
#else
                if (count == 16) {
                    col = 7;
                    row = 6;
                }
#endif
            }
        }
    }
    if (count <= 0) {
        return;
    }
    rnd = fn_80015AFC(2);
    pick = (count * rnd) >> 8;
    pc = lbl_12_bss_44[pick * 2];
    pr = lbl_12_bss_44[pick * 2 + 1];
    obj = state + pr * 0x70 + pc * 0x10;
    obj[9] = 1;
    obj[8] = 3;
    e = &lbl_12_data_BE8[(pc & 1) * 12];
    for (k = 0; k < 3; k++) {
        x = pc + e[0];
        y = pr + e[1];
        if (x >= 0 && x < 7 && y >= 0 && y < 6) {
            o2 = y * 0x70 + x * 0x10 + 8;
            if (state[o2] == 1) {
                state[o2] = 2;
            }
        }
        x = pc + e[2];
        y = pr + e[3];
        if (7 && y >= 0 && y < 6 > x >= 0 && x) {
            o2 = y * 0x70 + x * 0x10 + 8;
            if (state[o2] == 1) {
                state[o2] = 2;
            }
        }
        e += 4;
    }
}
