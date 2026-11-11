#include "types.h"

typedef struct Fifo Fifo;

struct Fifo {
    u8  pad0[8];
    u8 *pos;    /* 0x8 */
    u32 end;    /* 0xC */
};

extern Fifo *lbl_80386AF0;
extern const f32 lbl_8038AEF0;
extern f32 lbl_8038AEF4;
extern const f32 lbl_8038AEF8;
extern f32 lbl_8038AEFC;
extern const f32 lbl_8038AF00;
extern f32 lbl_8038AF04;
extern const f32 lbl_8038AF08;
extern const f32 lbl_8038AF0C;
extern const f32 lbl_8038AF10;
extern f32 lbl_8038AF14;
extern f32 lbl_8038AF18;
extern const f32 lbl_8038AF1C;

extern f64 fn_801FF5C8(f32 x);
extern void fn_8018199C(void);

#define FIFO_CHECK(N)                                                        \
    do {                                                                     \
        if ((u32)(lbl_80386AF0->pos + (N)) > (u32)lbl_80386AF0->end) {        \
            fn_8018199C();                                                   \
        }                                                                    \
    } while (0)

u32 fn_80183240(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4)
{
    f32 temp_f4;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f5;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    u16 var_r0;
    u32 var_r31;
    u16 temp_r4;
    u32 bits;
    f32 sp10;
    f32 spC;
    f32 sp8;

    var_r31 = arg1;
    if ((farg0 <= lbl_8038AEF0) || (farg0 > lbl_8038AEF4)) {
        var_r31 = 0;
    }
    temp_f4 = (f32)fn_801FF5C8((lbl_8038AEF8 * farg0) / lbl_8038AEFC);
    switch (var_r31) {
    case 1:
        var_f30 = lbl_8038AF04;
        var_f31 = lbl_8038AF00 * temp_f4;
        var_f29 = lbl_8038AEF0;
        break;
    case 2:
        var_f29 = lbl_8038AEF0;
        temp_f2 = lbl_8038AF08 - temp_f4;
        var_f31 = -temp_f4 / temp_f2;
        var_f30 = lbl_8038AF08 / temp_f2;
        break;
    case 3:
        var_f31 = lbl_8038AEF0;
        temp_f2 = lbl_8038AF08 - temp_f4;
        var_f30 = -temp_f4 / temp_f2;
        var_f29 = lbl_8038AF08 / temp_f2;
        break;
    case 4:
        temp_f3 = lbl_8038AF08 - temp_f4;
        temp_f3 = temp_f3 * temp_f3;
        var_f30 = lbl_8038AF0C / temp_f3;
        var_f31 = (temp_f4 * (temp_f4 - lbl_8038AF0C)) / temp_f3;
        var_f29 = lbl_8038AF10 / temp_f3;
        break;
    case 5:
        temp_f5 = lbl_8038AF08 - temp_f4;
        temp_f2 = temp_f5 * temp_f5;
        var_f31 = (lbl_8038AF14 * temp_f4) / temp_f2;
        var_f30 = (lbl_8038AF18 * (lbl_8038AF08 + temp_f4)) / temp_f2;
        var_f29 = lbl_8038AF14 / temp_f2;
        break;
    case 6:
        temp_f5 = lbl_8038AF08 - temp_f4;
        temp_f5 = temp_f5 * temp_f5;
        var_f30 = (lbl_8038AF18 * temp_f4) / temp_f5;
        var_f29 = lbl_8038AF1C / temp_f5;
        var_f31 = lbl_8038AF08 - ((lbl_8038AF0C * temp_f4 * temp_f4) / temp_f5);
        break;
    case 0:
    default:
        var_f30 = lbl_8038AEF0;
        var_f31 = lbl_8038AF08;
        var_f29 = var_f30;
        break;
    }
    var_r0 = 0x1F - CLZ(arg0);
    if (var_r0 > 7U) {
        var_r0 = 0;
    }
    temp_r4 = ((var_r0 * 0x10) & 0xFFF0) + 0x604;

    FIFO_CHECK(1);
    *lbl_80386AF0->pos++ = 0x10;
    FIFO_CHECK(2);
    *lbl_80386AF0->pos++ = 0x00;
    *lbl_80386AF0->pos++ = 0x02;
    FIFO_CHECK(2);
    *lbl_80386AF0->pos++ = (u8)(temp_r4 >> 8);
    *lbl_80386AF0->pos++ = (u8)temp_r4;
    sp10 = var_f31;
    FIFO_CHECK(4);
    bits = *(u32 *)(void *)&sp10;
    *lbl_80386AF0->pos++ = (u8)(bits >> 24);
    *lbl_80386AF0->pos++ = (u8)(bits >> 16);
    *lbl_80386AF0->pos++ = (u8)(bits >> 8);
    *lbl_80386AF0->pos++ = (u8)bits;
    spC = var_f30;
    FIFO_CHECK(4);
    bits = *(u32 *)(void *)&spC;
    *lbl_80386AF0->pos++ = (u8)(bits >> 24);
    *lbl_80386AF0->pos++ = (u8)(bits >> 16);
    *lbl_80386AF0->pos++ = (u8)(bits >> 8);
    *lbl_80386AF0->pos++ = (u8)bits;
    sp8 = var_f29;
    FIFO_CHECK(4);
    bits = *(u32 *)(void *)&sp8;
    *lbl_80386AF0->pos++ = (u8)(bits >> 24);
    *lbl_80386AF0->pos++ = (u8)(bits >> 16);
    *lbl_80386AF0->pos++ = (u8)(bits >> 8);
    *lbl_80386AF0->pos++ = (u8)bits;
}
