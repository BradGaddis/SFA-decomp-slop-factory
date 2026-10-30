/* GXBump.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x8015ACEC-0x8015AD5C (112 bytes)
 * covers these retail split units, in order:
 *   0x8015ACEC  fn_8015ACEC
 *   0x8015AD10  fn_8015AD10
 *   0x8015AD58  fn_8015AD58
 */
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

void fn_8015AD10(GXTevStageID tev_stage);
void fn_8015AD58(void);
void fn_8015ACEC(u8 nIndStages);
extern void fn_8015A8D8(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexFormat format, GXIndTexBiasSel bias_sel, GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s, GXIndTexWrap wrap_t, GXBool add_prev, GXBool utc_lod, GXIndTexAlphaSel alpha_sel);


#if DEBUG
#define GX_WRITE_SOME_REG5(a, b) \
do { \
    GX_WRITE_U8(a); \
    GX_WRITE_U32(b); \
    __gxVerif->rasRegs[(b >> 24) & 0xFF] = b; \
} while (0)
#else
#define GX_WRITE_SOME_REG5(a, b) \
do { \
    GX_WRITE_U8(a); \
    GX_WRITE_U32(b); \
} while (0)
#endif









void fn_8015ACEC(u8 nIndStages) {
    CHECK_GXBEGIN(353, "fn_8015ACEC");
    ASSERTMSGLINE(355, nIndStages <= 4, "fn_8015ACEC: Exceeds max. number of indirect texture stages");
    SET_REG_FIELD(356, __GXData->genMode, 3, 16, nIndStages);
    __GXData->dirtyState |= 6;
}

void fn_8015AD10(GXTevStageID tev_stage) {
    CHECK_GXBEGIN(373, "fn_8015AD10");
    fn_8015A8D8(tev_stage, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF, GX_ITW_OFF, GX_FALSE, GX_FALSE, GX_ITBA_OFF);
}











void fn_8015AD58(void) {}




