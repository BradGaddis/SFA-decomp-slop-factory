#include <dolphin/si.h>
#include <dolphin/vi.h>
#include "__os.h"

void fn_8013A038(void) {
    __SIRegs[SI_STATUS_IDX] = SI_COMCSR_TCINT_MASK;
}
