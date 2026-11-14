#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80017064(M2C_UNK);
extern "C" M2C_UNK fn_8001747C();
extern "C" M2C_UNK fn_80017958(M2C_UNK);
extern "C" M2C_UNK fn_80019344(M2C_UNK);
extern "C" M2C_UNK fn_8001F1BC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80020C78(M2C_UNK);
extern "C" M2C_UNK fn_8005753C(M2C_UNK);
extern "C" M2C_UNK fn_8005EA20(M2C_UNK);
extern "C" M2C_UNK fn_8006801C(M2C_UNK);
extern "C" M2C_UNK fn_80068420(M2C_UNK);
extern "C" M2C_UNK fn_800715CC(M2C_UNK);
extern "C" M2C_UNK fn_800954EC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800A94D0();
extern "C" M2C_UNK fn_800A94D4(M2C_UNK);
extern "C" M2C_UNK fn_800B15AC(M2C_UNK);
extern "C" M2C_UNK fn_80104F84(M2C_UNK);
extern "C" M2C_UNK fn_80107498(M2C_UNK);
extern "C" M2C_UNK fn_80108E94(M2C_UNK);
extern "C" M2C_UNK fn_8010E6B8(M2C_UNK);
extern "C" M2C_UNK fn_80114490(M2C_UNK);
extern "C" M2C_UNK fn_80126E4C(M2C_UNK);
extern "C" M2C_UNK fn_8012706C(M2C_UNK);
extern "C" M2C_UNK fn_801274EC(M2C_UNK);

extern "C" M2C_UNK fn_80114CD8();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80229748;

    extern M2C_UNK __attribute__((aligned(16))) jumptable_80229190;
extern "C" u32 fn_8005ECA4(u32 arg0) {
    u8 __attribute__((aligned(16))) temp_r3;
    u8 *var_r30;

    var_r30 = (unsigned char *) (*((u8 *)&lbl_80229748 + (arg0 * 0xC)));
loop_27:
    temp_r3 = M2C_FIELD(var_r30, u8 *, 0);
    if ((s8) temp_r3) {
        switch ((s8) temp_r3) {
        case 1:
            fn_80017958((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 2:
            fn_80068420((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 3:
            fn_800954EC((u32) (s8) M2C_FIELD(var_r30, u8 *, 1), (u32) (s8) M2C_FIELD(var_r30, u8 *, 2));
            fn_8001747C();
            break;
        case 5:
            fn_80019344((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 4:
            fn_800715CC((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 6:
            fn_800A94D4((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 7:
            fn_8005753C((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 8:
            fn_8005EA20((u32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 9:
            fn_800B15AC((u32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 10:
            fn_80107498((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 11:
            fn_80108E94((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 12:
            fn_8010E6B8((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 13:
            fn_80104F84((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 14:
            fn_80114490((u32) M2C_FIELD(var_r30, u8 *, 1));
            fn_8001747C();
            break;
        case 15:
            fn_8001F1BC((u32) M2C_FIELD(var_r30, u8 *, 1), (u32) M2C_FIELD(var_r30, u8 *, 2));
            fn_8001747C();
            break;
        case 16:
            fn_80020C78((u32) (s8) M2C_FIELD(var_r30, u8 *, 2));
            break;
        case 17:
            fn_801274EC((u32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            break;
        case 18:
            fn_80017064((s32) &jumptable_80229190);
            fn_8001747C();
            break;
        case 19:
            fn_8006801C((u32) &jumptable_80229190);
            fn_8001747C();
            break;
        case 21:
            fn_800A94D0();
            fn_8001747C();
            break;
        case 22:
            fn_80114CD8();
            fn_8001747C();
            break;
        case 23:
            fn_80126E4C((u32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            break;
        case 24:
            fn_8012706C((s32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            break;
        }
        var_r30 += 3;
        goto __attribute__((aligned(16))) loop_27;
    }
    return (u32) temp_r3;
}
