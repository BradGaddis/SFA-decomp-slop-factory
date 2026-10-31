#define GDSetTevIndirect fn_801827C4
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDSetTevIndirect(GXTevStageID tev_stage, GXIndTexStageID ind_stage,
                      GXIndTexFormat format, GXIndTexBiasSel bias_sel,
                      GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s,
                      GXIndTexWrap wrap_t, u8 add_prev, u8 utc_lod,
                      GXIndTexAlphaSel alpha_sel) {
    GDWriteBPCmd(BP_TEV_INDIRECT(
        ind_stage & 3,
        format & 3,
        bias_sel & 7,
        alpha_sel & 3,
        matrix_sel & 0xF,
        wrap_s & 7,
        wrap_t & 7,
        utc_lod & 1,
        add_prev & 1,
        0x10 + (tev_stage & 0xF)
    ));
}
