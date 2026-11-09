#include "types.h"

typedef struct S_fn_801CDC9C_0 {
    s32 f_1FC;
    u8 pad_000[0x1FC];
} S_fn_801CDC9C_0;
typedef struct S_fn_801CDC9C_1 {
    s32 f_000;
} S_fn_801CDC9C_1;
typedef struct S_fn_801CDC9C_2 {
    s32 f_000;
} S_fn_801CDC9C_2;
typedef struct S_fn_801CDC9C_3 {
    u8 pad_000[0x1EC];
    s32 f_1EC;
    u8 pad_1F0[4];
    s32 f_1F4;
    s32 f_1F8;
    s32 arr_1FC[1];
} S_fn_801CDC9C_3;
extern void fn_801CEA04(void *);
extern void fn_801CEA24(void *);

s32 fn_801CDC9C(S_fn_801CDC9C_0 *arg0, S_fn_801CDC9C_1 *arg1, S_fn_801CDC9C_2 *arg2) {
    S_fn_801CDC9C_3 *temp_r30;
    s32 var_r29;
    u8 sp8[8];

    temp_r30 = (S_fn_801CDC9C_3 *) ((unsigned char *) arg0 + 0xD28);
    fn_801CEA24(sp8);
    if ((temp_r30->f_1F4 - temp_r30->f_1F8) <= 0) {
        var_r29 = 0;
        arg1->f_000 = -1;
    } else {
        var_r29 = 1;
        arg2->f_000 = temp_r30->f_1EC;
        arg1->f_000 = temp_r30->arr_1FC[temp_r30->f_1F8 % 32];
        temp_r30->f_1F8 = temp_r30->f_1F8 + 1;
    }
    fn_801CEA04(sp8);
    return var_r29;
}
