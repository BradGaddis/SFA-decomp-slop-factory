/* Paired-single 6-float copy helpers for the GX projection setters.
 *
 * These two helpers are Metrowerks Paired-Single assembly. mwcc emits no psq_l /
 * psq_st from C (tools/knowledge.py: "body uses psq_l/ps_mul/ps_madd; mwcc emits
 * none of these from C"), and WriteProjPS stores to ONE address three times with
 * three different register pairs - no C source produces that either (a loop or an
 * unrolled copy always advances the displacement: 0, 8, 16; retail shows 0, 0, 0).
 *
 * They live in a header so the carved .c units stay pure C. Include this header
 * from a unit that needs them; the two units that do need different linkage:
 *
 *   fn_8015BD04  defines GX_PSQ_OUTOFLINE - its registered post chain runs
 *                trim_dead(..., Copy6Floats, WriteProjPS, __GXSetProjection), and
 *                trim_dead refuses a name it cannot find in .text, so the helpers
 *                must be emitted (plain `static`) and then trimmed.
 *   fn_8015BC60  does not - it carries no trim step, and retail's 164 B object has
 *                no out-of-line copy, so the helpers must stay `static inline`.
 */
#ifndef GF7E01_GX_PSQ_H
#define GF7E01_GX_PSQ_H

#ifdef GX_PSQ_OUTOFLINE
#define GX_PSQ_LINKAGE static
#else
#define GX_PSQ_LINKAGE static inline
#endif

GX_PSQ_LINKAGE void Copy6Floats(register const f32 src[6], register volatile f32* dest) {
    register f32 ps01, ps23, ps45;

    asm {
        psq_l  ps01,  0(src), 0, 0
        psq_l  ps23,  8(src), 0, 0
        psq_l  ps45, 16(src), 0, 0
        psq_st ps01,  0(dest), 0, 0
        psq_st ps23,  8(dest), 0, 0
        psq_st ps45, 16(dest), 0, 0
    }
}

GX_PSQ_LINKAGE void WriteProjPS(register const f32 proj[6], register volatile void* dest) {
    register f32 p01, p23, p45;

    asm {
        psq_l  p01,  0(proj), 0, 0
        psq_l  p23,  8(proj), 0, 0
        psq_l  p45, 16(proj), 0, 0
        psq_st p01,  0(dest), 0, 0
        psq_st p23,  0(dest), 0, 0
        psq_st p45,  0(dest), 0, 0
    }
}

#endif
