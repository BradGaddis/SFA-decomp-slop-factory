#include "types.h"

extern u8 lbl_9_bss_0[];
extern u8 lbl_802A2D0C[];
extern u8 fn_9_26C8[];

void fn_8001A598(u32 a, void *p);
u32 fn_8009F818(u32 a, u32 b);
u32 fn_8015FFD4(u32 a);
void fn_80160030(u32 a);
void fn_8_7CDC(u32 a, u32 b);
u32 fn_8_68C8(u32 a);
void fn_8_4D70(u32 a, void *fn);
void fn_8_4E04(u32 a);
u32 fn_8_4E24(u32 a);
void fn_8_4E54(u32 a, void *p);
void fn_800C3EB0(u32 a, u32 b, u32 c);
void fn_8017AF20(u32 a, u32 b, u32 c, u32 d);
void fn_8009F654(u32 a, u32 b, u32 c, void *d, u32 e);
void fn_8017A6A8(void);
void fn_800A9104(u32 a, u32 b);
void fn_800B0FA4(u32 a);
void fn_800B0514(u32 a, u32 b, void *c);
void fn_800B0074(u32 a, u32 b, u32 c);

u32 fn_9_61C(u32 state) {
    u32 v1;
    u32 v2;
    u32 best;
    u8 sp[0x40];
    u8 *bss = lbl_9_bss_0;
    u8 *obj;
    u32 i;

    fn_8001A598(state, sp + 0x10);
    if (*(s16 *) (sp + 0x38) != 3) {
        return 0xFFFFFFFF;
    }

    switch (state) {
    case 1:
        obj = *(u8 **) (bss + 0x260);
        *(u32 *) (obj + 0xC4) = fn_8009F818(*(u32 *) (obj + 0xD4), 0);
        *(u32 *) (obj + 0xC0) = fn_8015FFD4(0xC800);
        fn_8_7CDC(*(u32 *) (obj + 0xC0), 0xC800);
        *(u32 *) (obj + 0xBC) = fn_8_68C8(*(u32 *) (obj + 0xC4));
        fn_8_4D70(*(u32 *) (obj + 0xBC), fn_9_26C8);
        fn_8_4E04(*(u32 *) (obj + 0xBC));

        /* add `extern f32 fn_8009F818(s32);` at file scope if retail shows a bare `bl` with no conversion */
        v1 = fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), 0);
        fn_800C3EB0(*(u32 *) (obj + 0x40),
                    fn_8009F818(*(u32 *) (obj + 0xD4), 1), v1);
        fn_8017AF20(fn_8009F818(*(u32 *) (obj + 0xD8), 1), 0, 0, 0xFA);
        fn_8017AF20(fn_8009F818(*(u32 *) (obj + 0xD8), 2), 0x10020001, 1,
                    0xFA);
        fn_8017AF20(fn_8009F818(*(u32 *) (obj + 0xD8), 3), 0x10020002, 1,
                    0xFA);

        i = 0;
        do {
            obj = *(u8 **) (bss + 0x260);
            *(u32 *) (obj + 0x44 + i * 4) = 0x10010000 + i;
            fn_8017AF20(fn_8009F818(*(u32 *) (obj + 0xD8), i + 4),
                        *(u32 *) (obj + 0x44 + i * 4), 1, 0xFA);
            fn_8009F654(0, *(u32 *) (obj + 0xD8), i + 4, &v2, 0);
            fn_8017A6A8();
            i++;
        } while (i < fn_8_4E24(*(u32 *) (*(u8 **) (bss + 0x260) + 0xBC)));
        fn_8_4E54(*(u32 *) (*(u8 **) (bss + 0x260) + 0xBC),
                  *(u8 **) (bss + 0x260) + 0x44);
        break;

    case 2:
        obj = *(u8 **) (bss + 0x260);
        *(u32 *) (obj + 0xCC) = fn_8009F818(*(u32 *) (obj + 0xD8), 0);
        *(u32 *) (obj + 0xC8) = fn_8009F818(*(u32 *) (obj + 0xCC), 0);
        *(u32 *) (obj + 0xCC) = fn_8009F818(*(u32 *) (obj + 0xCC), 1);
        fn_800A9104(*(u32 *) (obj + 0xC8), lbl_802A2D0C[6]);
        *(u32 *) (obj + 0x1C0) = fn_8009F818(*(u32 *) (obj + 0xD8), 1);
        fn_800B0FA4(*(u32 *) (obj + 0x1C0));

        best = 0;
        for (i = 0; i < 10; i++) {
            *(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + i * 4) =
                fn_8009F818(*(u32 *) (*(u8 **) (bss + 0x260) + 0xD8), i + 2);
            v2 = *(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + i * 4);
            if (v2 > 1) {
                fn_800B0514(v2, (i + 1) * 0x2710, &v1);
                if (v1 > best) {
                    best = v1;
                }
            } else {
                *(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + i * 4) = 0;
            }
        }
        *(u32 *) (bss + 0x268) = fn_8015FFD4(best * 0x80);
        if (*(u32 *) (bss + 0x268) == 0) {
            return 0xFFFFFFFE;
        }
        *(u32 *) (bss + 0x26C) = fn_8015FFD4(best * 0x40);
        if (*(u32 *) (bss + 0x26C) == 0) {
            fn_80160030(*(u32 *) (bss + 0x268));
            return 0xFFFFFFFD;
        }
        for (i = 0; i < 10; i++) {
            if (*(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + i * 4) > 1) {
                fn_800B0074(
                    *(u32 *) (*(u8 **) (bss + 0x260) + 0x194 + i * 4),
                    *(u32 *) (bss + 0x268), *(u32 *) (bss + 0x26C));
            }
        }
        *(u32 *) (*(u8 **) (bss + 0x260) + 0x100) = 1;
        break;
    }
    return 0;
}
