#include "types.h"
u32 fn_801CEA04();
u32 fn_801CEA24();
s32 fn_801D946C();
s32 fn_801D987C();
u8 *fn_801D5F28(u8 *arg0)
{
    u32 sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 temp_r7_5;
    s32 temp_r7_6;
    s32 temp_r7_7;
    s32 temp_r7_8;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r3;
    u8 *temp_r6;
    u8 *var_r31;
    u8 *var_r5;
    u8 *var_r4;
    u32 b0;

    fn_801CEA24(&sp8);
    temp_r6 = (u8 *)(*(u32 *)((u8 *)(arg0) + 0x1FB8));
    var_r31 = (u8 *)NULL;
    var_r5 = (u8 *)NULL;
    var_r3 = 0;
    temp_r0 = (*(u32 *)((u8 *)(temp_r6) + 0x178));
    var_r4 = (u8 *)temp_r6 + 0x180;
    *((s32 *) &var_ctr) = temp_r0;
    if (temp_r0 > 0) {
        do {
            temp_r0_2 = (*(u32 *)((u8 *)(var_r4) + 0x0));
            if ((temp_r0_2 == 2) || (temp_r0_2 == 4)) {
                var_r3 += 1;
                if (var_r5 == NULL) {
                    var_r0 = 1;
                } else {
                    temp_r7 = (*(u32 *)((u8 *)(var_r4) + 0x48));
                    temp_r0_3 = (*(u32 *)((u8 *)(var_r5) + 0x48));
                    if (temp_r7 < temp_r0_3) {
                        var_r0 = 1;
                    } else if (temp_r7 > temp_r0_3) {
                        var_r0 = 0;
                    } else {
                        temp_r7_2 = (*(u32 *)((u8 *)(var_r4) + 0x8C));
                        temp_r0_4 = (*(u32 *)((u8 *)(var_r5) + 0x8C));
                        if (temp_r7_2 < temp_r0_4) {
                            var_r0 = 1;
                        } else if (temp_r7_2 > temp_r0_4) {
                            var_r0 = 0;
                        } else {
                            temp_r7_3 = (*(u32 *)((u8 *)(var_r4) + 0x88));
                            temp_r0_5 = (*(u32 *)((u8 *)(var_r5) + 0x88));
                            if (temp_r7_3 < temp_r0_5) {
                                var_r0 = 1;
                            } else if (temp_r7_3 > temp_r0_5) {
                                var_r0 = 0;
                            } else {
                                temp_r8 = (*(u32 *)((u8 *)(var_r5) + 0x6C));
                                temp_r7_4 = (*(u32 *)((u8 *)(var_r4) + 0x6C));
                                if ((s32) (temp_r7_4 - temp_r8) > 0x200) {
                                    var_r0 = 1;
                                } else if ((s32) (temp_r8 - temp_r7_4) > 0x200) {
                                    var_r0 = 0;
                                } else if (temp_r7_4 < temp_r8) {
                                    var_r0 = 1;
                                } else {
                                    var_r0 = 0;
                                }
                            }
                        }
                    }
                }
                if (var_r0 != 0) {
                    var_r31 = (u8 *)var_r5;
                    var_r5 = (u8 *)var_r4;
                } else {
                    if (var_r31 == NULL) {
                        var_r0_2 = 1;
                    } else {
                        temp_r7_5 = (*(u32 *)((u8 *)(var_r4) + 0x48));
                        temp_r0_6 = (*(u32 *)((u8 *)(var_r31) + 0x48));
                        if (temp_r7_5 < temp_r0_6) {
                            var_r0_2 = 1;
                        } else if (temp_r7_5 > temp_r0_6) {
                            var_r0_2 = 0;
                        } else {
                            temp_r7_6 = (*(u32 *)((u8 *)(var_r4) + 0x8C));
                            temp_r0_7 = (*(u32 *)((u8 *)(var_r31) + 0x8C));
                            if (temp_r7_6 < temp_r0_7) {
                                var_r0_2 = 1;
                            } else if (temp_r7_6 > temp_r0_7) {
                                var_r0_2 = 0;
                            } else {
                                temp_r7_7 = (*(u32 *)((u8 *)(var_r4) + 0x88));
                                temp_r0_8 = (*(u32 *)((u8 *)(var_r31) + 0x88));
                                if (temp_r7_7 < temp_r0_8) {
                                    var_r0_2 = 1;
                                } else if (temp_r7_7 > temp_r0_8) {
                                    var_r0_2 = 0;
                                } else {
                                    temp_r8_2 = (*(u32 *)((u8 *)(var_r31) + 0x6C));
                                    temp_r7_8 = (*(u32 *)((u8 *)(var_r4) + 0x6C));
                                    if ((s32) (temp_r7_8 - temp_r8_2) > 0x200) {
                                        var_r0_2 = 1;
                                    } else if ((s32) (temp_r8_2 - temp_r7_8) > 0x200) {
                                        var_r0_2 = 0;
                                    } else if (temp_r7_8 < temp_r8_2) {
                                        var_r0_2 = 1;
                                    } else {
                                        var_r0_2 = 0;
                                    }
                                }
                            }
                        }
                    }
                    if (var_r0_2 != 0) {
                        var_r31 = (u8 *)var_r4;
                    }
                }
            }
            var_r4 += 0xE0;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    if ((s32) (*(u32 *)((u8 *)(arg0) + 0x48)) != 4) {
        var_r0_3 = 0;
    } else if (var_r3 <= 1) {
        var_r0_3 = 0;
    } else if ((var_r3 == 2) && ((s32) (*(u32 *)((u8 *)(temp_r6) + 0x7C)) == 0)) {
        var_r0_3 = 0;
    } else if (fn_801D946C(arg0, 0xF) == 0) {
        var_r0_3 = 1;
    } else if (fn_801D987C(arg0, (*(u32 *)((u8 *)(var_r31) + 0x38)), (*(u32 *)((u8 *)(var_r31) + 0x3C))) != 0) {
        var_r0_3 = 1;
    } else {
        var_r0_3 = 0;
    }
    if (var_r0_3 == 0) {
        var_r31 = (u8 *)NULL;
    }
    fn_801CEA04(&sp8);
    return var_r31;
}
