#include "types.h"

typedef struct {
    u8 pad_000[0x38];
    f32 f38;
    f32 f3C;
    f32 f40;
    u8 pad_044[0x4];
    f32 f48;
    f32 f4C;
    u8 pad_050[0xC];
    s8 f5C;
} State;

extern State *lbl_802A2B60;
extern char *lbl_8025A998[];
extern void fn_800C7964(State *);
extern s32 fn_800C91A4(u32);
extern u32 fn_800A1460(u32, s32, s32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32, u32);

extern const f32 lbl_80389208;
extern f32 lbl_8038920C;
extern f32 lbl_80389214;
extern const f32 lbl_80389218;
extern const f32 lbl_8038921C;
extern const f32 lbl_80389220;
extern const f32 lbl_80389224;
extern const f32 lbl_80389228;
extern f32 lbl_8038922C;
extern f32 lbl_80389230;
extern f32 lbl_80389234;
extern const f32 lbl_80389238;
extern const f32 lbl_8038923C;
extern const f64 lbl_80389240;
extern f32 lbl_80385B00;

void fn_800C6980(State *arg0) {
    State *a = arg0;
    f32 temp_f25;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f25;
    s8 state;
    s32 i;
    s32 j;
    u32 len;
    s32 limit;
    char *p;
    char **names;
    s32 ret;
    s32 v;

    fn_800C7964(arg0);
    if (a->f48 <= lbl_8038920C) {
        a->f5C = -1;
    }
    temp_f30 = lbl_80389214;
    temp_f31 = lbl_80389240;
    names = lbl_8025A998;
    i = 0;
    do {
        temp_f28 = temp_f30 * (f32) i;
        if ((s8) a->f5C <= i) {
            if (a->f48 > temp_f28) {
                a->f40 = lbl_8038920C;
                a->f5C = (s8) (i + 1);
                a->f4C = a->f48;
            }
        }
        if (i <= (s8) a->f5C) {
            len = strlen(*names);
            temp_f25 = lbl_80389218 - lbl_8038921C * (f32) len;
            if (i == (s8) a->f5C) {
                limit = (s32) (lbl_80389220 * ((a->f48 - a->f4C) * (f32) (u32) strlen(*names)));
            } else {
                limit = strlen(*names);
            }
            var_f25 = temp_f25;
            a->f40 / lbl_80389220;
            p = *names;
            temp_f27 = lbl_80389230;
            j = 0;
            ret = (s32) ((lbl_80389228 * (temp_f28 + ((lbl_80389208 - a->f4C) - (a->f40 / lbl_80389220)))) + lbl_80389224);
            while (j < limit) {
                temp_f28 = a->f3C;
                v = fn_800C91A4((u8) *p);
                fn_800A1460(0x10003A1D, (s32) var_f25, (s32) ret, 0x10, 0xE4, 0x84, 0, 0,
                            lbl_8038922C, temp_f28, lbl_80389208, lbl_80389208,
                            lbl_8038921C * (f32) (v % 13),
                            temp_f27 * (f32) (v / 13),
                            lbl_8038921C, temp_f27, 0x10000714);
                var_f25 += lbl_8038921C;
                j += 1;
                p += 1;
            }
        }
        i += 1;
        names += 1;
    } while (i < 9);
    if (a->f40 >= lbl_8038920C) {
        a->f40 = a->f40 + lbl_80385B00;
        if (a->f40 > lbl_80389208) {
            a->f40 = lbl_80389208;
        }
    }
    if (a->f48 >= lbl_80389234) {
        if (a->f40 >= lbl_80389208) {
            temp_f25 = a->f38;
            v = fn_800C91A4(0x24);
            fn_800A1460(0x10003A1D, (s32) lbl_80389238, (s32) lbl_8038923C, 0x10, 0xE4, 0x84, 0, 0,
                        lbl_8038922C, temp_f25, lbl_80389208, lbl_80389208,
                        lbl_8038921C * (f32) (v % 13),
                        lbl_80389230 * (f32) (v / 13),
                        lbl_8038921C, lbl_80389230, 0x10000714);
        }
    }
}
