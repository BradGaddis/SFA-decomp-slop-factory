#include "types.h"

M2C_UNK fn_8015D25C(void *);                        /* extern */
M2C_UNK fn_8015D2A4(s32);                           /* extern */
M2C_UNK fn_8015D484(s32);                           /* extern */
M2C_UNK fn_8015D660(s32);                           /* extern */
M2C_UNK fn_8015D840(f32, f32, f32);                 /* extern */
M2C_UNK fn_8015D8DC(f32, f32, f32);                 /* extern */

void fn_8003D8A8(void *arg0) {
    u8 temp_r0;

    fn_8015D840(M2C_FIELD(arg0, f32 *, 0x40), M2C_FIELD(arg0, f32 *, 0x44), M2C_FIELD(arg0, f32 *, 0x48));
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x6C);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        fn_8015D2A4(M2C_FIELD(arg0, s32 *, 0x50));
        fn_8015D484(M2C_FIELD(arg0, s32 *, 0x54));
        fn_8015D660(M2C_FIELD(arg0, s32 *, 0x58));
        break;
    case 1:
        fn_8015D2A4(M2C_FIELD(arg0, s32 *, 0x50));
        fn_8015D660(M2C_FIELD(arg0, s32 *, 0x58));
        fn_8015D484(M2C_FIELD(arg0, s32 *, 0x54));
        break;
    case 2:
        fn_8015D484(M2C_FIELD(arg0, s32 *, 0x54));
        fn_8015D2A4(M2C_FIELD(arg0, s32 *, 0x50));
        fn_8015D660(M2C_FIELD(arg0, s32 *, 0x58));
        break;
    case 3:
        fn_8015D484(M2C_FIELD(arg0, s32 *, 0x54));
        fn_8015D660(M2C_FIELD(arg0, s32 *, 0x58));
        fn_8015D2A4(M2C_FIELD(arg0, s32 *, 0x50));
        break;
    case 4:
        fn_8015D660(M2C_FIELD(arg0, s32 *, 0x58));
        fn_8015D2A4(M2C_FIELD(arg0, s32 *, 0x50));
        fn_8015D484(M2C_FIELD(arg0, s32 *, 0x54));
        break;
    case 5:
        fn_8015D660(M2C_FIELD(arg0, s32 *, 0x58));
        fn_8015D484(M2C_FIELD(arg0, s32 *, 0x54));
        fn_8015D2A4(M2C_FIELD(arg0, s32 *, 0x50));
        break;
    }
    fn_8015D8DC(M2C_FIELD(arg0, f32 *, 0x5C), M2C_FIELD(arg0, f32 *, 0x60), M2C_FIELD(arg0, f32 *, 0x64));
    fn_8015D25C(arg0);
}
