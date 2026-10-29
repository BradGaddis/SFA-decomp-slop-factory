#include <dolphin/gd.h>
#include <math.h>

void GDSetLightDir(GXLightID light, f32 nx, f32 ny, f32 nz) {
    GDWriteXFCmdHdr(__GDLightID2Offset(light) + XF_LIGHT_DIR_ID, 3);
    GDWrite_f32(nx);
    GDWrite_f32(ny);
    GDWrite_f32(nz);
}
