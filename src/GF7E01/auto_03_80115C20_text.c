#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2B60[];

typedef struct Sub {
    u32 f_00;
    s16 f_04;
    s16 f_06;
    s32 f_08;
} Sub;

void fn_80115C20(void) {
    u8 *base;
    Sub *s;
    s32 i;
    s32 n;
    s32 avail;

    base = lbl_802A2B60;
    for (i = 0; i < 2; i++) {
        s = (Sub *) (base + 0x34);
        if (s->f_04 > 0) {
            n = s->f_08;
            if (n > 0) {
                s->f_08 = n - 1;
            } else {
                avail = (u8) s->f_00 - s->f_06;
                if (avail <= 0) {
                    s->f_04 = 0;
                    avail = 0;
                }
                s->f_00 = (s->f_00 & 0xFFFFFF00) | (avail & 0xFF);
                s->f_04 = s->f_04 - 1;
            }
        }
        base += 0x48;
        s = (Sub *) (base + 0x34);
        if (s->f_04 > 0) {
            n = s->f_08;
            if (n > 0) {
                s->f_08 = n - 1;
            } else {
                avail = (u8) s->f_00 - s->f_06;
                if (avail <= 0) {
                    s->f_04 = 0;
                    avail = 0;
                }
                s->f_00 = (s->f_00 & 0xFFFFFF00) | (avail & 0xFF);
                s->f_04 = s->f_04 - 1;
            }
        }
        base += 0x48;
    }
}
