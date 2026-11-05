#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

typedef struct __GXTexObjInt_struct {
    u32 mode0;
    u32 mode1;
    u32 image0;
    u32 image3;
    void* userData;
    GXTexFmt fmt;
    u32 tlutName;
    u16 loadCnt;
    u8 loadFmt;
    u8 flags;
} __GXTexObjInt;

GXBool fn_80159F04(const GXTexObj* to) {
    const __GXTexObjInt* t = (const __GXTexObjInt *)to;

    ASSERTMSGLINE(1144, to, "Texture Object Pointer is null");
    return (t->flags & 1) == 1;
}
