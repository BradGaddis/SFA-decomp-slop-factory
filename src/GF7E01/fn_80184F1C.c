/* GDSetBlendMode: the display list is written with an unchecked 32-bit store (no
 * overflow compare, one stw per command), matching retail.
 */
#include <dolphin/gx/GXCommandList.h>
#include <dolphin/gd/GDPixel.h>

typedef struct {
    u8 unk0[8];
    u8* ptr;
} GDWriteByte;

typedef struct {
    u8 unk0[8];
    u32* ptr;
} GDWriteWord;

extern GDWriteByte* lbl_80386AF0;

#define GDSetBlendMode fn_80184F1C

void GDSetBlendMode(GXBlendMode type, GXBlendFactor src_factor,
                    GXBlendFactor dst_factor, GXLogicOp logic_op) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((GDWriteWord*)lbl_80386AF0)->ptr++ = 0xFE00FFE3;
    *lbl_80386AF0->ptr++ = 0x61;
    *((GDWriteWord*)lbl_80386AF0)->ptr++ = BP_BLEND_MODE(
        type == GX_BM_BLEND || type == GX_BM_SUBTRACT,
        type == GX_BM_LOGIC,
        0,
        0,
        0,
        dst_factor,
        src_factor,
        type == GX_BM_SUBTRACT,
        logic_op,
        0x41);
}
