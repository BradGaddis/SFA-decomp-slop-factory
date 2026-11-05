#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"


void fn_8015A8D8(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexFormat format, GXIndTexBiasSel bias_sel, GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s, GXIndTexWrap wrap_t, GXBool add_prev, GXBool utc_lod, GXIndTexAlphaSel alpha_sel);

void fn_8015AD10(GXTevStageID tev_stage) {
    CHECK_GXBEGIN(373, "fn_8015AD10");
    fn_8015A8D8(tev_stage, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF, GX_ITW_OFF, GX_FALSE, GX_FALSE, GX_ITBA_OFF);
}
