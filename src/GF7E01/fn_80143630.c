#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"

extern void (*lbl_803866E8)();
void fn_801435D0(__OSInterrupt interrupt, OSContext* context);

PADSamplingCallback fn_80143630(PADSamplingCallback callback) {
    PADSamplingCallback prev;

    prev = lbl_803866E8;
    lbl_803866E8 = callback;
    if (callback) {
        fn_80139B28(fn_801435D0);
    } else {
        fn_80139BF4(fn_801435D0);
    }

    return prev;
}
