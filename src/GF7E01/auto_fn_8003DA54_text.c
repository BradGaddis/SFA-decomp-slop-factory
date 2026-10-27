#include "types.h"

M2C_UNK fn_8018090C();                              /* extern */
M2C_UNK fn_8018095C(s32);                           /* extern */
M2C_UNK fn_80180A2C(s32);                           /* extern */
M2C_UNK fn_80180B28(s32);                           /* extern */
M2C_UNK fn_80180BF4(f32, f32, f32);                 /* extern */
M2C_UNK fn_80180CC4(void *);                        /* extern */

void fn_8003DA54(u8 *arg0) {
    u8 temp_r0;

    fn_8018090C();
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x68);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        fn_8018095C(M2C_FIELD(arg0, s32 *, 0x50));
        fn_80180A2C(M2C_FIELD(arg0, s32 *, 0x54));
        fn_80180B28(M2C_FIELD(arg0, s32 *, 0x58));
        break;
    case 1:
        fn_8018095C(M2C_FIELD(arg0, s32 *, 0x50));
        fn_80180B28(M2C_FIELD(arg0, s32 *, 0x58));
        fn_80180A2C(M2C_FIELD(arg0, s32 *, 0x54));
        break;
    case 2:
        fn_80180A2C(M2C_FIELD(arg0, s32 *, 0x54));
        fn_8018095C(M2C_FIELD(arg0, s32 *, 0x50));
        fn_80180B28(M2C_FIELD(arg0, s32 *, 0x58));
        break;
    case 3:
        fn_80180A2C(M2C_FIELD(arg0, s32 *, 0x54));
        fn_80180B28(M2C_FIELD(arg0, s32 *, 0x58));
        fn_8018095C(M2C_FIELD(arg0, s32 *, 0x50));
        break;
    case 4:
        fn_80180B28(M2C_FIELD(arg0, s32 *, 0x58));
        fn_8018095C(M2C_FIELD(arg0, s32 *, 0x50));
        fn_80180A2C(M2C_FIELD(arg0, s32 *, 0x54));
        break;
    case 5:
        fn_80180B28(M2C_FIELD(arg0, s32 *, 0x58));
        fn_80180A2C(M2C_FIELD(arg0, s32 *, 0x54));
        fn_8018095C(M2C_FIELD(arg0, s32 *, 0x50));
        break;
    }
    fn_80180BF4(M2C_FIELD(arg0, f32 *, 0x40), M2C_FIELD(arg0, f32 *, 0x44), M2C_FIELD(arg0, f32 *, 0x48));
    fn_80180CC4(arg0 + 0x90);
}
