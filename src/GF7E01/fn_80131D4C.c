#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"


typedef char* (*ParseStringCallback)(u16, char*, OSFontHeader**, int*);

extern u16 lbl_803857B8;
extern ParseStringCallback lbl_803864E8;
char* fn_80132214(u16 encode, const char* string, OSFontHeader** pfont, int* pfontCode);

u16 fn_80131D4C(void) {
    if (lbl_803857B8 != 0xFFFF) {
        return lbl_803857B8;
    }

    switch (*(int*)OSPhysicalToCached(0xCC)) {
    case VI_NTSC:
        lbl_803857B8 = (__VIRegs[VI_DTV_STAT] & 2) ? OS_FONT_ENCODE_SJIS : OS_FONT_ENCODE_ANSI;
        break;
    case VI_PAL:
    case VI_MPAL:
    case VI_DEBUG:
    case VI_DEBUG_PAL:
    case VI_EURGB60:
    default:
        lbl_803857B8 = OS_FONT_ENCODE_ANSI;
    }

    lbl_803864E8 = (ParseStringCallback)fn_80132214;
    return lbl_803857B8;
}
