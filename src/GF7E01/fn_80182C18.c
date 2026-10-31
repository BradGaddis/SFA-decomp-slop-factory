#define GDSetIndTexOrder fn_80182C18
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDSetIndTexOrder(GXTexCoordID texCoord0, GXTexMapID texMap0,
                      GXTexCoordID texCoord1, GXTexMapID texMap1,
                      GXTexCoordID texCoord2, GXTexMapID texMap2,
                      GXTexCoordID texCoord3, GXTexMapID texMap3) {
    GDWriteBPCmd(BP_IND_TEX_ORDER(
        texMap0 & 7,
        texCoord0 & 7,
        texMap1 & 7,
        texCoord1 & 7,
        texMap2 & 7,
        texCoord2 & 7,
        texMap3 & 7,
        texCoord3 & 7,
        0x27
    ));
}
