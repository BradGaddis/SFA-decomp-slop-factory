/* GXTransform.c - reconstructed retail translation unit.
 *
 * One object = one unit: .text 0x8015BFA8-0x8015BFA8 covers these
 * retail split units, in order:
 *   0x8015BFA8  fn_8015BFA8   (GXSetViewportJitter)
 */

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "__gx.h"

#define GXSetViewportJitter fn_8015BFA8
#define __GXSetViewport fn_8015BF18
extern f32 lbl_8038AB44;

void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field) {
    CHECK_GXBEGIN(903, "GXSetViewport");  // not the correct function name

    if (field == 0) {
        top -= lbl_8038AB44;
    }

    __GXData->vpLeft = left;
    __GXData->vpTop = top;
    __GXData->vpWd = wd;
    __GXData->vpHt = ht;
    __GXData->vpNearz = nearz;
    __GXData->vpFarz = farz;
    
    __GXSetViewport();
    __GXData->bpSentNot = 1;
}
