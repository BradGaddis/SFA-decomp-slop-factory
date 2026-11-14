#include "types.h"

extern void fn_800A7208();
extern u8 *fn_8015FFD4();
extern void fn_8_7CDC();
extern s32 fn_8009F84C();
extern u32 fn_8009F818();
extern void fn_8017AF20();
extern void fn_80160A74();
extern void fn_8018CF2C();
extern u8 *fn_8_68C8();
extern void fn_8_4D70();
extern void fn_8_4E04();
extern void fn_8_4E54();
extern void fn_6_D27C();

extern u8 lbl_6_data_0[];
extern s16 lbl_8022BE10[];
extern s16 lbl_8022BE28[];

/* jumptable_6_data_B40 (10 entries) resolved from the data object addends:
 * i=0 -> the loop tail (no body), i=1..9 -> the nine bodies below. */
void fn_6_CF40(u8 *self) {
    u8 *p;
    u8 *data;
    s16 *s1;
    s16 *s2;
    s32 count;
    u32 n;
    s32 i;
    s32 k;
    s32 m;
    s32 o;
    s32 c;
    s32 pad;

    data = lbl_6_data_0;
    fn_800A7208(0);
    *(u8 **)(self + 0x40) = fn_8015FFD4(0x5000);
    fn_8_7CDC(*(u8 **)(self + 0x40), 0x5000);
    count = fn_8009F84C(*(u32 *)(self + 0x48));
    p = self + 0x1D8;

    for (i = 0; i < count; i++) {
        *(u32 *)(self + 0x134) = fn_8009F818(*(u32 *)(self + 0x48), i);
        if (i == 0) {
            n = fn_8009F818(*(u32 *)(self + 0x134), 0);
            if (n > 1) {
                *(u32 *)(self + 0x2AC) = n;
                *(u32 *)(self + 0x2A0) = *(u32 *)(self + 0x48) + 0x500000;
                *(u32 *)(self + 0x2A4) = *(u32 *)(self + 0x2A0) + 0x2000;
                *(u32 *)(self + 0x2A8) = *(u32 *)(self + 0x2A4) + 0x4000;
                fn_8017AF20(fn_8009F818(*(u32 *)(self + 0x2AC), 0), 0, 0, 0xFA);
                for (k = 0; k < 6; k++) {
                    fn_80160A74(fn_8009F818(*(u32 *)(self + 0x2AC), k * 2 + 2),
                                lbl_8022BE10[k * 2], 0);
                    fn_80160A74(fn_8009F818(*(u32 *)(self + 0x2AC), k * 2 + 3),
                                lbl_8022BE28[k * 2 + 0xC], 0);
                }
                fn_80160A74(fn_8009F818(*(u32 *)(self + 0x2AC), 1), 0x10064, 0);
            }
            if (fn_8009F818(*(u32 *)(self + 0x134), 1) > 1) {
                fn_8018CF2C(fn_8009F818(*(u32 *)(self + 0x134), 1),
                            fn_8009F818(*(u32 *)(self + 0x134), 2), &pad);
            }
        } else {
            *(u32 *)(p + 4) = fn_8009F818(*(u32 *)(self + 0x134), 0);
            *(u32 *)(p + 0) = (u32)fn_8_68C8(*(u32 *)(p + 4));
            fn_8_4D70(*(u32 *)(p + 0), fn_6_D27C);
            fn_8_4E04(*(u32 *)(p + 0));
            fn_8_4E54(*(u32 *)(p + 0), *(u32 *)(p + 8));
        }
        switch (i) {
        case 1:
            *(u8 **)(p + 0x10) = data + 0x6C;
            *(s32 *)(p + 0xC) = 0xA;
            break;
        case 2:
            *(u8 **)(p + 0x10) = data + 0x1CC;
            *(s32 *)(p + 0xC) = 3;
            break;
        case 3:
            *(u8 **)(p + 0x10) = data + 0x10C;
            *(s32 *)(p + 0xC) = 9;
            break;
        case 4:
            *(u8 **)(p + 0x10) = data + 0x19C;
            *(s32 *)(p + 0xC) = 3;
            break;
        case 5:
            *(u8 **)(p + 0x10) = data + 0x1FC;
            *(s32 *)(p + 0xC) = 5;
            break;
        case 6:
            *(u8 **)(p + 0x10) = data + 0x24C;
            *(s32 *)(p + 0xC) = 2;
            break;
        case 7:
            *(u8 **)(p + 0x10) = data + 0x26C;
            *(s32 *)(p + 0xC) = 0xD;
            break;
        case 8:
            *(u8 **)(p + 0x10) = data + 0x33C;
            *(s32 *)(p + 0xC) = 4;
            break;
        case 9:
            *(u8 **)(p + 0x10) = data + 0x37C;
            *(s32 *)(p + 0xC) = 0x1E;
            break;
        }
        p += 0x14;
    }
    fn_800A8D5C(0);
    fn_800A6ECC(0);
    fn_800A16B4(0);
}
