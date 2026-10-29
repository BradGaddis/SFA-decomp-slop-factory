#include <dolphin/gd.h>
#include <math.h>

void GDSetLightPos(GXLightID light, f32 x, f32 y, f32 z) {
    GDWriteXFCmdHdr(__GDLightID2Offset(light) + XF_LIGHT_POS_ID, 3);
    GDWrite_f32(x);
    GDWrite_f32(y);
    GDWrite_f32(z);
}
