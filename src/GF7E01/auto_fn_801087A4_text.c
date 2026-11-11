#include "types.h"

extern const f32 lbl_80389FE8;
extern const f32 lbl_80389FF0;

void fn_8015D1C4();
void fn_8015D660(u32);
void fn_8015D840(f32, f32, f32);
void fn_8015E8A8(void *, void *, void *);
f32 fn_8015ECE4(void *);
void fn_8015CD34();
void fn_8015D484(u32);
void fn_8015EAE8(void *, void *);
void fn_8015E904(void *, void *);
f32 fn_8015ECBC(void *, void *);
void fn_8015CD98();
void fn_8015EA1C(void *, void *);

void fn_801087A4(u8 *arg0) {
    f32 sp20[3] __attribute__((aligned(16)));
    f32 sp10[3] __attribute__((aligned(16)));
    u8 *row;
    u8 *ent;
    u8 *p28;
    u8 *p29;
    u8 *p30;
    u8 *p31;
    s32 i;
    s32 j;
    f32 f;

    ent = arg0;
    row = arg0;
    for (i = 0; i < 4; i++) {
        fn_8015D1C4();
        fn_8015D660(*(u32 *) (row + 0x36C) + 0x8000);
        fn_8015D840(-*(f32 *) (row + 0x360), -*(f32 *) (row + 0x368), lbl_80389FE8);
        p31 = ent;
        p30 = ent;
        p29 = ent;
        p28 = row + 0x360;
        for (j = 0; j < 4; j++) {
            if (i != j) {
                f = *(f32 *) (p31 + 0x130);
                if (lbl_80389FE8 != f && lbl_80389FF0 == f) {
                    fn_8015E8A8(sp20, p30 + 0xF0, p28);
                    *(f32 *) (p31 + 0x120) = fn_8015ECE4(sp20);
                    sp10[0] = lbl_80389FE8;
                    sp10[1] = lbl_80389FE8;
                    sp10[2] = lbl_80389FF0;
                    fn_8015CD34();
                    fn_8015D1C4();
                    fn_8015D484(*(u32 *) (row + 0x36C));
                    fn_8015EAE8(sp10, sp10);
                    fn_8015E904(sp20, sp20);
                    fn_8015E904(sp10, sp10);
                    if (fn_8015ECBC(sp20, sp10) < lbl_80389FE8) {
                        *(u8 *) (p29 + 0x170) = 1;
                    } else {
                        *(u8 *) (p29 + 0x170) = 0;
                    }
                    fn_8015CD98();
                    sp20[0] = *(f32 *) (p30 + 0xF0);
                    sp20[1] = *(f32 *) (p30 + 0xF8);
                    sp20[2] = lbl_80389FE8;
                    fn_8015EA1C(sp20, sp20);
                    if (lbl_80389FE8 == sp20[0] && lbl_80389FE8 == sp20[1]) {
                        *(f32 *) (p31 + 0x130) = lbl_80389FE8;
                    } else {
                        fn_8015E904(sp20, sp20);
                        *(f32 *) (p30 + 0x140) = sp20[0];
                        *(f32 *) (p30 + 0x144) = sp20[1];
                        *(f32 *) (p30 + 0x148) = lbl_80389FE8;
                    }
                }
            }
            p30 += 0xC;
            p29 += 1;
            p31 += 4;
        }
        ent += 0xA0;
        row += 0x10;
    }
}
