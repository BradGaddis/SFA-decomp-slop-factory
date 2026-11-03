#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


void fn_80159F1C(GXTexObj* obj, GXTexRegion* region, GXTexMapID id);

void fn_8015A098(GXTexObj* obj, GXTexMapID id) {
    GXTexRegion* r;

    CHECK_GXBEGIN(1318, "fn_8015A098");
    ASSERTMSGLINEV(1319, id < 8, "%s: invalid texture map ID", "fn_8015A098");
    ASSERTMSGLINEV(1324, __GXData->texRegionCallback, "%s: Tex/Tlut Region Callback not set", "fn_8015A098");
    r = __GXData->texRegionCallback(obj, id);
    ASSERTMSGLINEV(1326, r, "%s: Tex/Tlut Region Callback returns NULL", "fn_8015A098");
    fn_80159F1C(obj, r, id);
}
