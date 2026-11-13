#include "types.h"

__declspec(section ".data") extern s32 lbl_8036AA9C;
__declspec(section ".data") extern M2C_UNK lbl_8036AAAC;
__declspec(section ".data") extern s32 lbl_8036C110;
__declspec(section ".data") extern s32 lbl_8036C114;
__declspec(section ".data") extern s32 lbl_8036C118;
__declspec(section ".data") extern s32 lbl_8036C11C;
__declspec(section ".data") extern s32 lbl_8036C120;
__declspec(section ".data") extern s32 lbl_8036C124;
__declspec(section ".data") extern s32 lbl_8036C128;
__declspec(section ".data") extern s32 lbl_8036C134;
__declspec(section ".data") extern s32 lbl_8036C138;

    extern M2C_UNK fn_801BE2FC;
    extern M2C_UNK fn_801C2794;
void fn_801B7670(u32 arg0) {
    u16 s0;
    s32 temp_r12;
    s32 var_r22;
    u32 temp_r6;
    void *temp_r22;

    temp_r12 = arg0 + 0x380;
    temp_r6 = arg0 + 0x400;
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) lbl_8036C110;
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (lbl_8036C114 - 0x10);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (lbl_8036C118 - 0x20);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (lbl_8036C11C - 0x20);
    M2C_FIELD(arg0, s32 *, 0x20) = a = (s32) lbl_8036C120;   /* once, before the first call that uses it */;
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) lbl_8036C124;
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) lbl_8036C128;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(&lbl_8036AAAC, s32 *, 0x50) + 0x1260);
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(&lbl_8036AAAC, s32 *, 0x50) + 0x1280);
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (M2C_FIELD(&lbl_8036AAAC, s32 *, 0x50) + 0x1120);
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(&lbl_8036AAAC, s32 *, 0x50) + 0x1100);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(&lbl_8036AAAC, s32 *, 0x50) + 0x1160);
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) lbl_8036AA9C;
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) M2C_FIELD(arg0, s32 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x114) = temp_r12;
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (arg0 + 0xD00);
    M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) + 0x180);
    M2C_FIELD(arg0, s32 *, 0x368) = (s32) (arg0 + 0x480);
    M2C_FIELD(arg0, s32 *, 0x36C) = (s32) (arg0 + 0x500);
    M2C_FIELD(arg0, s32 *, 0x370) = (s32) (arg0 + 0x580);
    M2C_FIELD(arg0, s32 *, 0x374) = (s32) (arg0 + 0x600);
    M2C_FIELD(arg0, s32 *, 0x378) = temp_r12;
    M2C_FIELD(arg0, u32 *, 0x37C) = temp_r6;
    M2C_FIELD(arg0, s32 *, 0x2E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x18C) = 0;
    fn_801DF4C0(arg0 + 0x190, (u32) &lbl_8036AAAC, 0x10U, temp_r6);
    fn_801B50D8(arg0 + 0x250);
    fn_801B2FD0((s32) arg0);
    temp_r22 = (void *) (arg0 + 0x78);
    fn_801B09C0(temp_r22);
    M2C_FIELD(temp_r22, s32 *, 0x48) = (s32) (arg0 + 0xD00);
    M2C_FIELD(temp_r22, s32 *, 0x2C) = (s32) (arg0 + 0x680);
    M2C_FIELD(temp_r22, s32 *, 0x30) = (s32) (arg0 + 0x368);
    fn_801B79D4(arg0 + 0x1D0);
    M2C_FIELD(arg0, s32 *, 0x1300) = 0;
    M2C_FIELD(arg0, s32 *, 0x1304) = 0;
    var_r22 = 0;
    M2C_FIELD(arg0, s32 *, 0x1328) = (s32) lbl_8036C138;
    M2C_FIELD(arg0, s32 *, 0x132C) = (s32) lbl_8036C134;
    M2C_FIELD(arg0, s32 *, 0x358) = 0;
    M2C_FIELD(arg0, s32 *, 0x35C) = 0;
    M2C_FIELD(arg0, s32 *, 0x360) = 0;
    M2C_FIELD(arg0, s32 *, 0x364) = 0;
    M2C_FIELD(arg0, s32 *, 0x1314) = 0;
    M2C_FIELD(arg0, s32 (**)(void *, void *), 0x1318) = (int (*)(void *, void *)) (fn_801C2794);
    M2C_FIELD(arg0, s32 (**)(void *, void *), 0x131C) = (int (*)(void *, void *)) (fn_801BE2FC);
    M2C_FIELD(arg0, s32 *, 0x1324) = (s32) M2C_FIELD(arg0, s32 *, 0x1AC);
    do {
        fn_801B72C8((s32) arg0, var_r22, 0, 0, 0);
        var_r22 += 1;
    } while (var_r22 < 4);
    fn_801B72B4((void *) arg0, 0, 0);
    M2C_FIELD(arg0, s32 *, 0x188) = 2;
}
