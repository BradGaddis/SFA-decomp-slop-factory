#include "types.h"

typedef struct {
    u8 b[0x40];
} S;

extern u8 lbl_9_bss_0[];
extern u8 lbl_802A2D0C[];
extern u8 fn_9_26C8[];

u32 fn_8009F818(u32 a, u32 b);
void fn_8001A598(u32 a, void *p);
u32 fn_8015FFD4(u32 a);
void fn_80160030(u32 a);
void fn_8_7CDC(u32 a, u32 b);
u32 fn_8_68C8(u32 a);
void fn_8_4D70(u32 a, void *fn);
void fn_8_4E04(u32 a);
u32 fn_8_4E24(u32 a);
void fn_8_4E54(u32 a, void *p);
void fn_800C3EB0(u32 a, u32 b, u32 c, u32 d);
void fn_8017AF20(u32 a, u32 b, u32 c, u32 d);
void fn_8009F654(u32 a, u32 b, u32 c, void *d, u32 e);
void fn_8017A6A8(void);
void fn_800A9104(u32 a, u32 b);
void fn_800B0FA4(u32 a);
void fn_800B0514(u32 a, u32 b, void *c);
void fn_800B0074(u32 a, u32 b, u32 c);

u32 fn_9_61C(u32 state) {
    S s;
    u8 *bss = lbl_9_bss_0;
    u32 ret = 0;
    s32 i;
    s32 off;
    s32 best;
    s32 best2;
    u32 tmp1;
    u32 tmp2;

    fn_8001A598(state, &s);
    if (*(s16 *) (s.b + 0x38) == 3) {
        switch (state) {
        case 1:
            {
                u8 *obj = *(u8 **) (bss + 0x260);
                u32 v;

                *(u32 *) (obj + 0xC4) = fn_8009F818(*(u32 *) (obj + 0xD4), 0);
                *(u32 *) (obj + 0xC0) = fn_8015FFD4(0xC800);
                fn_8_7CDC(*(u32 *) (obj + 0xC0), 0xC800);
                *(u32 *) (obj + 0xBC) = fn_8_68C8(*(u32 *) (obj + 0xC4));
                fn_8_4D70(*(u32 *) (obj + 0xBC), fn_9_26C8);
                fn_8_4E04(*(u32 *) (obj + 0xBC));

                v = fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), 0);
                fn_800C3EB0(*(u32 *) (*(u8 **) (bss + 0x260) + 0x40),
                            fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD4), 1),
                            v,
                            (u32) *(u8 * volatile *) (bss + 0x260));
                fn_8017AF20(fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), 1),
                            0, 0, 0xFA);
                fn_8017AF20(fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), 2),
                            0x10020001, 1, 0xFA);
                fn_8017AF20(fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), 3),
                            0x10020002, 1, 0xFA);
            }

            i = 0;
            off = 0;
            while (i < (s32) fn_8_4E24(*(u32 *) (*(u8 **) (bss + 0x260) + 0xBC))) {
                *(u32 *) (*(u8 **) (bss + 0x260) + 0x44 + off) = 0x10010000 + i;
                fn_8017AF20(fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), (u32) i + 4),
                            *(u32 *) (*(u8 **) (bss + 0x260) + 0x44 + off), 1, 0xFA);
                fn_8009F654(0, *(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), i + 4, &tmp1, 0);
                fn_8017A6A8();
                off += 4;
                i++;
            }
            fn_8_4E54(*(u32 *) (*(u8 **) (bss + 0x260) + 0xBC),
                      *(u8 **) (bss + 0x260) + 0x44);
            break;

        case 2:
            *(u32 *) (*(u8 **) (bss + 0x260) + 0xCC) =
                fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), 0);
            *(u32 *) (*(u8 **) (bss + 0x260) + 0xC8) =
                fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xCC), 0);
            *(u32 *) (*(u8 **) (bss + 0x260) + 0xCC) =
                fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xCC), 1);
            fn_800A9104(*(u32 *) (*(u8 **) (bss + 0x260) + 0xC8),
                        lbl_802A2D0C[6]);
            *(u32 *) (*(u8 **) (bss + 0x260) + 0x1C0) =
                fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), 1);
            fn_800B0FA4(*(u32 *) (*(u8 **) (bss + 0x260) + 0x1C0));

            best = 0;
            i = 0;
            off = 0;
            while (i < 10) {
                *(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + off) =
                    fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), i + 2);
                if (*(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + off) > 1) {
                    fn_800B0514(*(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + off),
                                (i + 1) * 0x2710, &tmp2);
                    if (tmp2 > best) {
                        best = tmp2;
                    }
                } else {
                    *(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + off) = 0;
                }
                off += 4;
                i++;
            }

            best2 = best * 2;
            *(u32 *) (bss + 0x268) = fn_8015FFD4(best * 0x80);
            if (*(u32 *) (bss + 0x268) == 0) {
                return 0xFFFFFFFE;
            }
            *(u32 *) (bss + 0x26C) = fn_8015FFD4(best2 * 0x20);
            if (*(u32 *) (bss + 0x26C) == 0) {
                fn_80160030(*(u32 *) (bss + 0x268));
                return 0xFFFFFFFD;
            }
            i = 0;
            off = 0;
            while (i < 10) {
                if (*(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + off) > 1) {
                    fn_800B0074(*(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + off),
                                *(u32 *) (bss + 0x268), *(u32 *) (bss + 0x26C));
                }
                off += 4;
                i++;
            }
            *(u32 *) (*(u8 **) (bss + 0x260) + 0x100) = 1;
            break;
        }
    } else {
        ret = 0xFFFFFFFF;
    }
    return ret;
}