#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


#define CHECK_ATTRNAME5(line, attr)  ASSERTMSGLINE(line, (attr) >= GX_VA_POS && (attr) <= GX_LIGHT_ARRAY, "GXSetArray: Invalid vertex attribute name")

void fn_8015775C(GXAttr attr, void* base_ptr, u8 stride) {
    GXAttr cpAttr;
    u32 phyAddr;

    attr;  // needed to match

    CHECK_GXBEGIN(963, "fn_8015775C");
    if (attr == GX_VA_NBT) {
        attr = GX_VA_NRM;
    }

    CHECK_ATTRNAME5(966, attr);
    cpAttr = attr - GX_VA_POS;
    phyAddr = (u32)base_ptr & 0x3FFFFFFF;

    GX_WRITE_SOME_REG2(8, cpAttr | 0xA0, phyAddr, cpAttr - 12);
    GX_WRITE_SOME_REG3(8, cpAttr | 0xB0, stride, cpAttr - 12);
}
