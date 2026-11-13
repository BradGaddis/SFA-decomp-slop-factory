#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015D2A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D484(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D660(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D840(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D8DC(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801621B0(void *, M2C_UNK);

extern "C" u32 fn_801225EC(u32 arg0) {
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s32 temp_r27;
    u8 *phi_r30;
    s32 phi_r3;
    s32 phi_r29;
    s32 phi_r27;
    s32 phi_r3_2;
    u32 phi_r3_3;

    phi_r30 = (unsigned char *) ((void *) arg0);
    phi_r29 = 0;
    phi_r27 = 0;
    do {
        fn_8015D1C4();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        temp_r3 = M2C_FIELD(phi_r30, s16 *, 0xEC);
        if (temp_r3 != 0) {
            fn_8015D2A4((u32) temp_r3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        temp_r3_2 = M2C_FIELD(phi_r30, s16 *, 0xEE);
        if (temp_r3_2 != 0) {
            fn_8015D484((u32) temp_r3_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        temp_r3_3 = M2C_FIELD(phi_r30, s16 *, 0xF0);
        phi_r3 = (s32) temp_r3_3;
        if (temp_r3_3) {
            phi_r3 = fn_8015D660((u32) temp_r3_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        fn_8015D8DC(phi_r3, ((s32)0), ((s32)0));
        temp_r27 = phi_r27 + 1;
        phi_r30 += 6;
        phi_r29 += 4;
        phi_r27 = temp_r27;
        /* add `extern f32 fn_801621B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        phi_r3_3 = fn_801621B0(*(M2C_FIELD(arg0, u8 ***, 0x114) + phi_r29), ((s32)0));
    } while (temp_r27 < 4);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x11C) >= 0) {
        fn_8015D1C4();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        temp_r3_4 = M2C_FIELD(arg0, s16 *, 0x104);
        if (temp_r3_4 != 0) {
            fn_8015D2A4((u32) temp_r3_4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        temp_r3_5 = M2C_FIELD(arg0, s16 *, 0x106);
        if (temp_r3_5 != 0) {
            fn_8015D484((u32) temp_r3_5, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        temp_r3_6 = M2C_FIELD(arg0, s16 *, 0x108);
        phi_r3_2 = (s32) temp_r3_6;
        if (temp_r3_6 != 0) {
            phi_r3_2 = fn_8015D660((u32) temp_r3_6, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        fn_8015D8DC(phi_r3_2, ((s32)0), ((s32)0));
        phi_r3_3 = fn_801621B0( (void *)(M2C_UNK)(M2C_FIELD(arg0, s32 *, 0x11C)) , ((s32)0));
    }
    return phi_r3_3;
}
