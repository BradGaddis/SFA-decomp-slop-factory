#include "types.h"

typedef void (*VFn)(void *);

M2C_UNK memset(u32, M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80217978;
__declspec(section ".data") extern M2C_UNK lbl_802179C8;
extern M2C_UNK (*lbl_80350B28)();
extern M2C_UNK (*lbl_80350B2C)(u32);

void fn_801A3310(u8 *arg0) {
    void *obj;
    void *temp_r30;
    s32 var_r29;
    u8 *var_r30;

    if (arg0 == NULL) {
        fn_8019EA08((u32) &lbl_802179C8);
        return;
    }
    if (((M2C_UNK (*)()) lbl_80350B28) != NULL) {
        lbl_80350B28();
    }
    if (((M2C_UNK (*)(u32)) lbl_80350B2C) != NULL) {
        lbl_80350B2C((u32) arg0);
    }
    if (M2C_FIELD(arg0, s8 *, 0) == 1) {
        if (arg0 == NULL) {
            fn_8019EA08((u32) &lbl_80217978);
        } else {
            obj = M2C_FIELD(arg0, void **, 8);
            if (obj != NULL) {
                fn_801A1A48(obj);
            }
            fn_8019DBD0();
            if (M2C_FIELD(arg0, s8 *, 2) == 4) {
                fn_801A834C(M2C_FIELD(arg0, void **, 0x94));
                obj = M2C_FIELD(arg0, void **, 0x14);
                if (obj != NULL) {
                    ((VFn) M2C_FIELD(M2C_FIELD(obj, void **, 0), VFn *, 0x14))(obj);
                }
            }
            fn_8019DBD0();
            fn_801A560C(M2C_FIELD(arg0, s32 *, 0xC), 0);
            fn_801A55EC(M2C_FIELD(arg0, s32 *, 0xC), 0);
            fn_80198DC0(M2C_FIELD(arg0, s32 *, 4));
            if (M2C_FIELD(arg0, s8 *, 2) == 2) {
                obj = M2C_FIELD(arg0, void **, 0x14);
                if (obj != NULL) {
                    M2C_FIELD(arg0, void **, 0x14) = NULL;
                    ((VFn) M2C_FIELD(M2C_FIELD(obj, void **, 0), VFn *, 0xC))(obj);
                }
            }
            obj = M2C_FIELD(arg0, void **, 0x74);
            if (obj != NULL) {
                fn_8019D9A8(obj);
            }
            M2C_FIELD(arg0, void **, 0x14) = NULL;
            arg0[1] = 0;
            arg0[0xA8] = 0;
            fn_8019DBB0();
            fn_8019DBB0();
        }
    }
    if (M2C_FIELD(arg0, u32 *, 0xC) != 0) {
        obj = (void *) M2C_FIELD(arg0, u32 *, 0xC);
        M2C_FIELD(arg0, u32 *, 0xC) = 0;
        fn_801A562C(obj);
    }
    if (M2C_FIELD(arg0, u32 *, 4) != 0) {
        obj = (void *) M2C_FIELD(arg0, u32 *, 4);
        M2C_FIELD(arg0, u32 *, 4) = 0;
        fn_80198EC0(obj);
    }
    temp_r30 = M2C_FIELD(arg0, void **, 8);
    if (temp_r30 != NULL) {
        M2C_FIELD(arg0, void **, 8) = NULL;
        fn_801A1670(temp_r30, 0, 0);
        fn_801A1B3C(temp_r30);
    }
    obj = M2C_FIELD(arg0, void **, 0x94);
    if (obj != NULL) {
        M2C_FIELD(arg0, void **, 0x94) = NULL;
        fn_801A8644(obj);
    }
    fn_8019DBD0();
    obj = M2C_FIELD(arg0, void **, 0x10);
    if (obj != NULL) {
        M2C_FIELD(arg0, void **, 0x10) = NULL;
        ((VFn) M2C_FIELD(M2C_FIELD(obj, void **, 0), VFn *, 0xC))(obj);
    }
    var_r30 = arg0;
    for (var_r29 = 0; var_r29 < (s8) M2C_FIELD(arg0, u8 *, 3); var_r29++) {
        obj = M2C_FIELD(var_r30, void **, 0x18);
        if (obj != NULL) {
            M2C_FIELD(var_r30, void **, 0x18) = NULL;
            ((VFn) M2C_FIELD(M2C_FIELD(obj, void **, 0), VFn *, 0xC))(obj);
        }
        obj = M2C_FIELD(var_r30, void **, 0x78);
        if (obj != NULL) {
            M2C_FIELD(var_r30, void **, 0x78) = NULL;
            ((VFn) M2C_FIELD(M2C_FIELD(obj, void **, 0), VFn *, 0xC))(obj);
        }
        obj = M2C_FIELD(var_r30, void **, 0x80);
        if (obj != NULL) {
            M2C_FIELD(var_r30, void **, 0x80) = NULL;
            ((VFn) M2C_FIELD(M2C_FIELD(obj, void **, 0), VFn *, 0xC))(obj);
        }
        var_r30 += 4;
    }
    obj = M2C_FIELD(arg0, void **, 0x74);
    if (obj != NULL) {
        M2C_FIELD(arg0, void **, 0x74) = NULL;
        fn_8019DB6C(obj);
    }
    memset((u32) arg0, 0, 0xC0);
    arg0[0] = 0;
    fn_8019DBB0();
}
