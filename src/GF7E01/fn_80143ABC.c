#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"

void fn_80143ABC(u8 vol) {
    OLD_SET_REG_FIELD(945, __AIRegs[1], 8, 0, vol);
}
