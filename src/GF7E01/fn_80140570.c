#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/si.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"
#include "__os.h"
#include "__vi.h"

extern volatile u32 lbl_80386664;
extern OSThreadQueue lbl_8038666C;

void fn_80140570(void) {
    BOOL enabled;
    u32 count;

    enabled = OSDisableInterrupts();
    count = lbl_80386664;
    do {
        fn_80136C44(&lbl_8038666C);
    } while (count == lbl_80386664);
    OSRestoreInterrupts(enabled);
}
