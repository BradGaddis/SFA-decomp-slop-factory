#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

GXTexRegionCallback fn_8015A260(GXTexRegionCallback f) {
    GXTexRegionCallback oldcb = __GXData->texRegionCallback;

    __GXData->texRegionCallback = f;
    return oldcb;
}
