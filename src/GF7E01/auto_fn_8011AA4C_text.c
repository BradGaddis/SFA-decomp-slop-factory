#include "types.h"

extern u8 lbl_802A2B60[];

u32 fn_8011DADC(u32);
u32 fn_8011C6F0(u32);
u32 fn_8011AAB4(u32);

u32 fn_8011AA4C(u32 arg0, u32 arg1) {
    if (lbl_802A2B60[0x13D] != 1) {
        switch (arg1) {
        case 18:
            break;
        case 20:
            break;
        case 22:
            break;
        case 23:
            break;
        case 24:
            break;
        case 26:
            break;
        case 27:
            break;
        case 28:
            break;
        case 29:
            break;
        case 25:
            return fn_8011DADC(arg0);
        case 19:
            return fn_8011C6F0(arg0);
        case 21:
            return fn_8011AAB4(arg0);
        }
    }
    return arg0;
}
