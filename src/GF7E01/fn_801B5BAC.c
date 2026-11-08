#include "types.h"
extern u32 fn_801C2794();

s32 fn_801B48A8(u32);                               /* extern */
u32 fn_801C69C4(u32, u32, u32, u32, u32, u32, u32, u32); /* extern */
s32 fn_801FBB0C(s32);                               /* extern */
extern void fn_801BE2FC();
__declspec(section ".data") extern M2C_UNK lbl_8021A174;
__declspec(section ".data") extern M2C_UNK lbl_8021A17C;
__declspec(section ".data") extern s32 lbl_8036C12C;
__declspec(section ".data") extern s32 lbl_8036C130;
__declspec(section ".data") extern s32 lbl_8036C134;
__declspec(section ".data") extern s32 lbl_8036C138;

u32 fn_801B5BAC(u32 arg0, u32 arg1, u32 arg2) {
    s32 var_r25;
    u8 *temp_r26;
    u32 var_r31;
    var_r31 = 0;
    var_r25 = 0;
    while (var_r25 < (s32) (arg2 - 4)) {
        temp_r26 = (u8 *)(arg1 + var_r25) + 4;
        if (strncmp(temp_r26, (u32) &lbl_8021A174, 7U) == 0) {
            if (fn_801FBB0C((s32)(temp_r26 + 0x10)) == 0) { M2C_FIELD(arg0, s32 *, 0x1314) = 0; }
            else { M2C_FIELD(arg0, s32 *, 0x1314) = 3; }
        }
        if (strncmp(temp_r26, (u32) &lbl_8021A17C, 7U) == 0) {
            M2C_FIELD(arg0, s32 *, 0x35C) = fn_801FBB0C((s32)(temp_r26 + 0x10));
            M2C_FIELD(arg0, s32 *, 0x360) = fn_801FBB0C((s32)(temp_r26 + 0x18));
            M2C_FIELD(arg0, s32 *, 0x364) = fn_801FBB0C((s32)(temp_r26 + 0x20));
        }
        if (fn_801B48A8((u32)temp_r26) != 0) { break; }
        var_r25 += 1;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1314) == 0) {
        M2C_FIELD(arg0, u32 (**)(u32,u32,u32,u32,u32,u32,u32,u32), 0x1318) = fn_801C2794;
        M2C_FIELD(arg0, s32 *, 0x1328) = (s32) lbl_8036C138;
        M2C_FIELD(arg0, s32 *, 0x132C) = (s32) lbl_8036C134;
    } else {
        M2C_FIELD(arg0, u32 (**)(u32,u32,u32,u32,u32,u32,u32,u32), 0x1318) = fn_801C69C4;
        M2C_FIELD(arg0, s32 *, 0x1328) = (s32) lbl_8036C130;
        M2C_FIELD(arg0, s32 *, 0x132C) = (s32) lbl_8036C12C;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x35C) == 8) { var_r31 = -1U; }
    else {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x1314) == 0) {
            M2C_FIELD(arg0, u32 (**)(u32,u32,u32,u32,u32,u32,u32,u32), 0x1318) = fn_801C2794;
        } else {
            M2C_FIELD(arg0, u32 (**)(u32,u32,u32,u32,u32,u32,u32,u32), 0x1318) = fn_801C69C4;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x131C) = (int *)(&fn_801BE2FC);
    }
    return var_r31;
}
