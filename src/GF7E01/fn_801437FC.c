#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "__gx.h"

u32 fn_801438D4(void);
u32 fn_80143AAC(void);
u8 fn_80143AD8(void);
u8 fn_80143B04(void);
void fn_80143ABC(u8 vol);
void fn_80143AE8(u8 vol);
void fn_80143E00(void);

void fn_801437FC(u32 state) {
    BOOL old;
    u8 vol_left;
    u8 vol_right;

    if (state != fn_801438D4()) {
        if (fn_80143AAC() == 0 && state == AI_STREAM_START) {
            vol_left = fn_80143B04();
            vol_right = fn_80143AD8();
            fn_80143AE8(0);
            fn_80143ABC(0);
            old = OSDisableInterrupts();
            fn_80143E00();
            OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 5, 1);
            OLD_SET_REG_FIELD(0, __AIRegs[0], 1, 0, AI_STREAM_START);
            OSRestoreInterrupts(old);
            fn_80143ABC(vol_left);
            fn_80143AE8(vol_right);
            return;
        }
        OLD_SET_REG_FIELD(653, __AIRegs[0], 1, 0, state);
    }
}
