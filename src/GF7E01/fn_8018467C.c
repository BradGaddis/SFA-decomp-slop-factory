#define GDSetChanAmbColor fn_8018467C
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>

void GDSetChanAmbColor(GXChannelID chan, GXColor color) {
    GDWriteXFCmd((chan & 1) + XF_REG_AMBIENT0_ID, color.r << 24 | color.g << 16 | color.b << 8 | color.a);
}