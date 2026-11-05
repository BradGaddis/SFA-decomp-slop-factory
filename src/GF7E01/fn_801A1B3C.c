#include "types.h"

typedef struct {
    u8 field_0;
    s8 field_1;
    s8 field_2;
    u8 pad3[5];
    u32 field_8;
    u8 padC[0x18];
    u32 field_24;
    u8 pad28[0x1E];
    s8 field_46;
    s8 field_47;
    u8 field_48;
} Obj;

extern void fn_801A73C0(u32 arg);
extern void fn_801AB624(void);
extern void fn_801AB594(void);
extern void fn_8019EAFC(void);
extern void *memset(void *, s32, u32);

void fn_801A1B3C(Obj *arg0) {
    u32 temp_r3;

    if (arg0 == (Obj *)0) {
        return;
    }

    if (arg0->field_8 != 0 && arg0->field_46 == 0) {
        fn_801A73C0(arg0->field_8);
    }
    fn_801AB624();
    arg0->field_1 = 1;
    arg0->field_2 = 0;
    arg0->field_24 = 0;
    fn_801AB594();
    fn_801AB624();
    if (arg0->field_1 == 2 && arg0->field_2 == 1) {
        arg0->field_48 = 1;
        if (arg0->field_47 == 1) {
            arg0->field_47 = 0;
        }
    } else {
        arg0->field_1 = 1;
    }
    fn_801AB594();
    do {
        fn_8019EAFC();
    } while (arg0->field_1 != 1 || arg0->field_24 != 0);


    temp_r3 = M2C_FIELD(arg0, u32 *, 8);
    if ((temp_r3 != 0U) && ((s8) M2C_FIELD(arg0, u8 *, 0x46) == 0)) {
        fn_801A73C0((s32) temp_r3);
    }
    fn_801AB624();
    M2C_FIELD(arg0, u8 *, 1) = 1U;
    M2C_FIELD(arg0, u8 *, 2) = 0U;
    M2C_FIELD(arg0, u32 *, 0x24) = 0U;
    fn_801AB594();
    fn_801AB624();
    if (((s32) M2C_FIELD(arg0, u8 *, 1) == 2) && ((s32) M2C_FIELD(arg0, u8 *, 2) == 1)) {
        M2C_FIELD(arg0, s8 *, 0x48) = 1;
        if ((s32) M2C_FIELD(arg0, u8 *, 0x47) == 1) {
            M2C_FIELD(arg0, u8 *, 0x47) = 0U;
        }
    } else {
        M2C_FIELD(arg0, u8 *, 1) = 1U;
    }
    fn_801AB594();
    do {
loop_9:
        fn_8019EAFC();
        if ((s32) M2C_FIELD(arg0, u8 *, 1) != 1) {
            goto loop_9;
        }
    } while ((u32) M2C_FIELD(arg0, u32 *, 0x24) != 0U);
    fn_801AB624();
    if (((s32) M2C_FIELD(arg0, u8 *, 1) == 2) && ((s32) M2C_FIELD(arg0, u8 *, 2) == 1)) {
        M2C_FIELD(arg0, s8 *, 0x48) = 1;
        if ((s32) M2C_FIELD(arg0, u8 *, 0x47) == 1) {
            M2C_FIELD(arg0, u8 *, 0x47) = 0U;
        }
    } else {
        M2C_FIELD(arg0, u8 *, 1) = 1U;
    }
    fn_801AB594();
    fn_801AB624();
    if ((s32) M2C_FIELD(arg0, u8 *, 0x49) == 1) {
        M2C_FIELD(arg0, u8 *, 0x46) = 1U;
    }
    M2C_FIELD(arg0, s8 *, 0x45) = 0;
    fn_801AB594();
loop_19:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x49) != 0) {
        fn_8019EAFC();
        goto loop_19;
    }
    arg0->field_0 = 0;
    memset((void *)arg0, 0, 0x60);
}
