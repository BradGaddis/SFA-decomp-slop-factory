#include "types.h"

u32 fn_80196E04(u32 arg0) {
    switch ((s32) arg0) {                           /* irregular */
    case 0:
        return 0U;
    case -1:
        return 0xFDFFFFF6U;
    case -3:
        return 0xFEFFFFFFU;
    case -4:
        return 0xFDFFFFFAU;
    case -5:
        return 0xFCFFFFFEU;
    case -6:
        return 0xFDFFFFFBU;
    case -7:
        return 0xFDFFFFFDU;
    case -8:
        return 0xFDFFFFFAU;
    case -9:
        return 0xFDFFFFFEU;
    case -10:
        return 0xFDFFFFF8U;
    case -11:
        return 0xFDFFFFFEU;
    case -12:
        return 0xFD000000U;
    case -14:
        return 0xFCFFFFFFU;
    case -128:
        return 0xFDFFFFF6U;
    default:
        return 0xFDFFFFF6U;
    }
}
