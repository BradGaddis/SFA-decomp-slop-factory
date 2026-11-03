#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

GXTlutRegionCallback fn_8015A274(GXTlutRegionCallback f) {
    GXTlutRegionCallback oldcb = __GXData->tlutRegionCallback;

    __GXData->tlutRegionCallback = f;
    return oldcb;
}
