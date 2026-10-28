#include <dolphin.h>
#include "__gx.h"

extern void fn_8012D470(void);
extern void fn_80158358(void);

#define PPCSync fn_8012D470
#define __GXSetDirtyState fn_80158358

void fn_80157B00(void) {
    if (__GXData->dirtyState) {
        __GXSetDirtyState();
    }

    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);

    PPCSync();
}
