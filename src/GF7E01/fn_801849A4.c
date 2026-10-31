#define GDSetChanCtrl fn_801849A4
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>

void GDSetChanCtrl(GXChannelID chan, u8 enable, GXColorSrc amb_src, GXColorSrc mat_src, u32 light_mask, GXDiffuseFn diff_fn, GXAttnFn attn_fn) {
    u32 reg;

    reg = XF_REG_CHAN_CTRL(mat_src, enable, light_mask & 0xF, amb_src, attn_fn == GX_AF_SPEC ? GX_DF_NONE : diff_fn, attn_fn != GX_AF_NONE, attn_fn != GX_AF_SPEC, (light_mask >> 4) & 0xF);
    GDWriteXFCmd((chan & 3) + XF_REG_COLOR0CNTRL_ID, reg);

    if (chan == 4 || chan == 5) {
        GDWriteXFCmd(chan + XF_REG_MATERIAL0_ID, reg);
    }
}