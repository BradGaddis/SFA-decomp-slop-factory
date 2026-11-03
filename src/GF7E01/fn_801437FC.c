#include "types.h"

u32 fn_801438D4();
u32 fn_80143AAC();
u32 fn_80143B04();
u32 fn_80143AD8();
void fn_80143AE8(u32);
void fn_80143ABC(u32);
void fn_80143E00();
u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32);

void fn_801437FC(u32 arg0) {
    u32 level;
    u32 var_r30;
    u32 var_r29;

    var_r29 = arg0;
    if (fn_801438D4() == arg0) {
        return;
    }
    if (fn_80143AAC() == 0 && arg0 == 1) {
        var_r30 = fn_80143B04();
        var_r29 = fn_80143AD8();
        fn_80143AE8(0);
        fn_80143ABC(0);
        level = OSDisableInterrupts();
        fn_80143E00();
        M2C_FIELD((void *) 0xCC006C00, u32 *, 0) =
            (M2C_FIELD((void *) 0xCC006C00, u32 *, 0) & ~0x20) | 0x20;
        M2C_FIELD((void *) 0xCC006C00, u32 *, 0) =
            (M2C_FIELD((void *) 0xCC006C00, u32 *, 0) & ~1) | 1;
        OSRestoreInterrupts(level);
        fn_80143ABC(var_r30);
        fn_80143AE8(var_r29);
    } else {
        M2C_FIELD((void *) 0xCC006C00, u32 *, 0) =
            (M2C_FIELD((void *) 0xCC006C00, u32 *, 0) & ~1) | arg0;
    }
}
