#include "types.h"

__declspec(section ".data") extern u8 lbl_19_data_B388[];
__declspec(section ".data") extern u8 lbl_19_bss_18[];

extern void fn_19_6360(void);
extern void fn_19_6600(void);
extern void fn_19_68C0(void);
extern void fn_19_6FA0(void);
extern void fn_19_7680(void);
extern void fn_19_7D80(u16);
extern void fn_19_7E60(void);
extern void fn_19_80A0(void);
extern void fn_19_8600(void);
extern void fn_19_8CC0(void);

void fn_19_9560(u16 arg, u8 val) {
    u8 *base = lbl_19_data_B388;
    u8 *b = lbl_19_bss_18;

    base[0x60 + arg] = val;
    if (arg >= 0xC0) {
        switch (b[0x1C]) {
        case 1:
            fn_19_6360();
            break;
        case 0:
            fn_19_6600();
            break;
        }
        return;
    }
    if (arg > 0x17) {
        fn_19_8600();
        return;
    }
    switch ((u32)arg >> 2) {
    case 0:
        fn_19_68C0();
        break;
    case 1:
        fn_19_6FA0();
        break;
    case 2:
        fn_19_80A0();
        break;
    case 3:
        fn_19_7680();
        break;
    case 4:
        fn_19_7D80(arg);
        break;
    case 5:
        if (arg == 0x17) {
            if (val & 0x80) {
                *(u32 *) (base + 0x3AC) = 0x280;
                *(u32 *) (base + 0x3B0) = 0xA0;
                b[4] = 0;
            } else {
                u32 v = 0x7D1C / *(u32 *) (base + 0x3BC);

                b[4] = 1;
                *(u32 *) (base + 0x3AC) = v;
                *(u32 *) (base + 0x3B0) = v >> 2;
            }
            fn_19_8CC0();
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
                    fn_19_7E60();
                }
            }
        }
        break;
    }
}
