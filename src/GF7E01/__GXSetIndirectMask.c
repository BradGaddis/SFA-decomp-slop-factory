#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

#undef GX_WRITE_SOME_REG5

#define GX_WRITE_SOME_REG5(a, b) \
do { \
    GX_WRITE_U8(a); \
    GX_WRITE_U32(b); \
} while (0)

void __GXSetIndirectMask(u32 mask);

void __GXSetIndirectMask(u32 mask) {
    SET_REG_FIELD(664, __GXData->bpMask, 8, ~0xFF, mask);

    GX_WRITE_SOME_REG5(GX_LOAD_BP_REG, __GXData->bpMask);
    __GXData->bpSentNot = 0;
}
