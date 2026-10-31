#define GDSetLightDir fn_80183E2C
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>

void GDSetLightDir(GXLightID light, f32 nx, f32 ny, f32 nz) {
    GDWriteXFCmdHdr(__GDLightID2Offset(light) + XF_LIGHT_DIR_ID, 3);
    GDWrite_f32(nx);
    GDWrite_f32(ny);
    GDWrite_f32(nz);
}