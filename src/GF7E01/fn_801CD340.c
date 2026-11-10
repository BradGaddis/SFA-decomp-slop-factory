#include "types.h"

typedef struct {
    u32 w[6];
} Blk18;

typedef struct {
    u32 w[2];
} Blk8;

extern s32 fn_801CEB3C(s32, s32);
extern s32 fn_801DB13C(s32, s32);
extern void fn_801D8B74(void *);
extern void fn_801CEA24(Blk8 *);
extern void fn_801CEA04(Blk8 *);

u32 fn_801CD340(u32 arg0, u8 *arg1) {
    Blk8 sp8;
    s32 temp_r30;
    s32 var_r0;
    s32 var_r0_2;
    u8 *temp_r29;
    u8 *temp_r28;

    if (*(u32 *)(arg1 + 4) == 0) {
        var_r0 = -1;
    } else if (*(s32 *)(arg1 + 0) == 0) {
        if (*(u32 *)(arg1 + 8) == 0) {
            var_r0 = -1;
        } else if (*(s32 *)(arg1 + 0xC) <= 0) {
            var_r0 = -1;
        } else if (*(s32 *)(arg1 + 0x14) > 0) {
            var_r0 = -1;
        } else {
            goto block_9;
        }
    } else {
block_9:
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return fn_801CEB3C((s32)arg0, -0xFFFBF8);
    }
    if (fn_801DB13C((s32)arg0, 1) != 0) {
        var_r0_2 = 0;
    } else if (fn_801DB13C((s32)arg0, 2) != 0) {
        var_r0_2 = 1;
    } else if (fn_801DB13C((s32)arg0, 3) != 0) {
        var_r0_2 = 2;
    } else {
        var_r0_2 = 0;
    }
    temp_r28 = (u8 *)(arg0 + (var_r0_2 * 0x74));
    temp_r29 = temp_r28 + 0x1318;
    if (*(s32 *)(temp_r28 + 0x1308) != 4) {
        return fn_801CEB3C((s32)arg0, -0xFFFBF7);
    }
    temp_r30 = *(u32 *)(arg1 + 4) != 0;
    fn_801CEA24(&sp8);
    *(s32 *)(temp_r28 + 0x130C) = temp_r30;
    *(Blk18 *)temp_r29 = *(Blk18 *)arg1;
    *(s32 *)(temp_r29 + 0x24) = *(s32 *)(temp_r29 + 0x20) = *(s32 *)(temp_r29 + 0x1C) =
        *(s32 *)(temp_r29 + 0x18) = 0;
    fn_801D8B74(temp_r29 + 0x28);
    fn_801CEA04(&sp8);
    return 0;
}
