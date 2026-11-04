/* GDSetBlendModeEtc: retail writes the display list through an unchecked 32-bit
 * store (no overflow compare, one stw per command), so the two pointer types below
 * are the write path; the command words are the shipped GD macro expansions.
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

#define GDSetBlendModeEtc fn_80184FD0

void GDSetBlendModeEtc(GXBlendMode type, GXBlendFactor src_factor,
                       GXBlendFactor dst_factor, GXLogicOp logic_op,
                       u8 color_update_enable, u8 alpha_update_enable,
                       u8 dither_enable) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((GDWriteWord*)lbl_80386AF0)->ptr++ = BP_BLEND_MODE(
        type == GX_BM_BLEND || type == GX_BM_SUBTRACT,
        type == GX_BM_LOGIC,
        dither_enable,
        color_update_enable,
        alpha_update_enable,
        dst_factor,
        src_factor,
        type == GX_BM_SUBTRACT,
        logic_op,
        0x41);
}
