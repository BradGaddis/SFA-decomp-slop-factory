#define fn_21_9560 fn_21_9580
#include "types.h"

__declspec(section ".data") extern u8 lbl_21_data_7390[];
__declspec(section ".data") extern u8 lbl_21_bss_18[];

extern void fn_21_6380(void);
extern void fn_21_6620(void);
extern void fn_21_68E0(void);
extern void fn_21_6FC0(void);
extern void fn_21_76A0(void);
extern void fn_21_7DA0(u16);
extern void fn_21_7E80(void);
extern void fn_21_80C0(void);
extern void fn_21_8620(void);
extern void fn_21_8CE0(void);

void fn_21_9560(u16 arg, u8 val) {
    u8 *ob = lbl_21_data_7390;
    u8 *b = lbl_21_bss_18;

    ob[0x60 + arg] = val;
    if (arg >= 0xC0) {
        switch (b[0x1C]) {
        case 1:
            fn_21_6380();
            break;
        case 0:
            fn_21_6620();
            break;
        }
        return;
    }
    if (arg > 0x17) {
        fn_21_8620();
        return;
    }
    switch ((u32)arg >> 2) {
    case 0:
        fn_21_68E0();
        break;
    case 1:
        fn_21_6FC0();
        break;
    case 2:
        fn_21_80C0();
        break;
    case 3:
        fn_21_76A0();
        break;
    case 4:
        fn_21_7DA0(arg);
        break;
    case 5:
        if (arg == 0x17) {
            if (val & 0x80) {
                *(u32 *) (ob + 0x3AC) = 0x280;
                *(u32 *) (ob + 0x3B0) = 0xA0;
                b[4] = 0;
            } else {
                u32 v = 0x7D1C / *(u32 *) (ob + 0x3BC);

                b[4] = 1;
                *(u32 *) (ob + 0x3AC) = v;
                *(u32 *) (ob + 0x3B0) = v >> 2;
            }
            fn_21_8CE0();
        } else {
            if ((val & 1) == 0) {
                b[0x24] = 0;
            }
            if ((val & 2) == 0) {
                b[0x70] = 0;
            }
            if ((val & 4) == 0) {
                b[0xBC] = 0;
            }
            if ((val & 8) == 0) {
                b[0x108] = 0;
            }
            if ((val & 0x10) == 0) {
                b[0x154] = 0;
            }
            if ((val & 0x10) != 0) {
                if (b[0x154] == 0) {
                    fn_21_7E80();
                }
            }
        }
        break;
    }
}
