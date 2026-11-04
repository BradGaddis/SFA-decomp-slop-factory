#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"
#include "__dvd.h"


void __OSGetExecParams(OSExecParams* params);

void __OSGetExecParams(OSExecParams* params) {
    if (0x80000000 <= (u32)__OSExecParams) {
        memcpy(params, __OSExecParams, sizeof(OSExecParams));
    } else {
        params->valid = FALSE;
    }
}

/* Pool constants the split assigns to this unit (.sdata2 0x8038A930..0x8038A978).
   The shipped source kept them anonymous; the split names them by address, and they
   keep their exact bit patterns, so they stay u32. */
const u32 lbl_8038A930 = 0x3f000000;
const u32 lbl_8038A934 = 0x41800000;
const u32 lbl_8038A938 = 0x3dc8b439;
const u32 lbl_8038A93C = 0x3e839581;
const u32 lbl_8038A940 = 0x3f010625;
const u32 lbl_8038A944 = 0x43000000;
const u32 lbl_8038A948 = 0x3ee0c49c;
const u32 lbl_8038A94C = 0xbe178d50;
const u32 lbl_8038A950 = 0x3e94fdf4;
const u32 lbl_8038A954 = 0x3ebc6a7f;
const u32 lbl_8038A958 = 0x3d916873;
const u32 lbl_8038A95C = 0x436b0000;
const u32 lbl_8038A960 = 0x43700000;
const f64 lbl_8038A968 = 4503599627370496.0;
const u32 lbl_8038A970 = 0x2abe003d;
const u32 lbl_8038A974 = 0x003d003d;
