#include "types.h"

typedef struct {
    u32 w[10];
} Tbl;

extern Tbl lbl_8020A498;
extern u8 lbl_802272B8[];
extern u8 lbl_802B2BC0[];
extern s32 lbl_80385D60;
extern u32 lbl_80385D50;
extern f32 lbl_80387650;
extern f64 lbl_80387658;
extern void fn_8003E14C(s32 a0, Tbl *t, void *b, s32 z, f32 f);
extern s32 fn_8003E900(s32 a0, s32 b);
extern void fn_80040C8C(void *dst, void *src, s32 a, f32 f);
extern void fn_8003E738(s32 a0, void (*fn)(void));
extern void fn_80043B28(void);

void fn_800433EC(s32 a0, u8 *a1)
{
    u32 buf[3];
    Tbl t = lbl_8020A498;
    u8 *p;

    buf[0] = (u32)a1;
    buf[1] = (u32)(a1 + 0x80);
    buf[2] = (u32)(a1 + 0x90);
    fn_8003E14C(a0, &t, buf, 0, lbl_80387650);
    p = (u8 *)fn_8003E900(a0, 0);
    if (p == 0) {
        goto end;
    }
    if (*(s32 *)(p + 0x300) == 1) {
        goto end;
    }
    *(s32 *)(p + 0x2f4) = 1;
    *(s32 *)(p + 0x2f8) = 0;
    *(s32 *)(p + 0x2fc) = 0;
    if (*(s32 *)(p + 0x2f4) < 5) {
        fn_80040C8C(p + 0x110,
                    lbl_802272B8 + lbl_80385D60 * 0xa0 + *(s32 *)(p + 0x2f4) * 0x20,
                    *(s32 *)(p + 0x2fc), (f32) * (s32 *)(p + 0x2f8));
    } else {
        fn_80040C8C(p + 0x110, lbl_802B2BC0, *(s32 *)(p + 0x2fc),
                    (f32) * (s32 *)(p + 0x2f8));
    }
    *(s32 *)(p + 0x300) = *(s32 *)(p + 0x2f4);
    *(s32 *)(p + 0x2f4) = -1;
end:
    lbl_80385D50 = *(u32 *)(a1 + 0x2b0);
    fn_8003E738(a0, fn_80043B28);
}
