#include "types.h"

extern s32 fn_80200828(s32, s32, s32);

void fn_802006A0(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp24;
    s32 sp20;
    u8 *var_r26;
    s32 var_r30;
    void *temp_r28;
    u32 b0;

    var_r30 = arg2;
    var_r26 = (unsigned char *) (arg1);
    M2C_FIELD((void *)0xCC006800, s32 *, 0x28) = (s32) ((*(s32 *)0xCC006828 & 0x405) | 0xC0);
    sp24 = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    fn_80200828((s32) &sp24, 4, 1);
    do {
        temp_r28 = (s32 *)0xCC000000 + 0x6800;
    } while (M2C_FIELD(temp_r28, s32 *, 0x34) & 1);
loop_7:
    if (var_r30 != 0) {
        fn_80200828((s32) &sp20, 4, 0);
        do {

        } while (M2C_FIELD(temp_r28, s32 *, 0x34) & 1);
        var_r30 -= 4;
        *var_r26 = sp20;
        var_r26 += 4;
        if (var_r30 < 0) {
            var_r30 = 0;
        }
        goto loop_7;
    }
    M2C_FIELD((void *)0xCC006800, s32 *, 0x28) = (s32) (M2C_FIELD((void *)0xCC006800, s32 *, 0x28) & 0x405);
}
