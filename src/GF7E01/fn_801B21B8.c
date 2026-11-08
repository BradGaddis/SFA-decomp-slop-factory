#include "types.h"

__declspec(section ".data") extern u32 lbl_8036A4E0;
typedef struct Hcb { void (*fn)(u32); u32 arg; u32 unk8; } Hcb;
__declspec(section ".data") extern Hcb *lbl_8036A4E8;

u32 fn_801B21B8(s32 *arg0) {
    s32 var_r0;
    Hcb *cb;

    lbl_8036A4E0 = (u32) arg0;
    if (arg0 == 0) {
        var_r0 = -1;
    } else if (*arg0 == 1) {
        var_r0 = -1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        cb = lbl_8036A4E8;
        cb->unk8 = 0xFF020103;
        if (cb->fn != 0) { cb->fn(cb->arg); }
        return 0xFF020103;
    }
    *arg0 = 1;
    return 0;
}
