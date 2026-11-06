#include "types.h"

typedef struct S_fn_801E50E4_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 pad_008[0x38];
    s32 f_040;
} S_fn_801E50E4_0;
typedef struct S_fn_801E50E4_1 {
    s32 f_000;
} S_fn_801E50E4_1;
typedef struct S_fn_801E50E4_2 {
    s32 f_000;
} S_fn_801E50E4_2;
extern s32 fn_801DA7D4(s32, s32, s32);
extern void fn_801E0538(u32, ...);
extern void fn_801E3E14(u32);
extern u8 lbl_8021BDAC[];
extern u8 lbl_8021BDD8[];

void fn_801E50E4(S_fn_801E50E4_0 *arg0, S_fn_801E50E4_1 *arg1, S_fn_801E50E4_2 *arg2) {
    s32 var_r0;

    if (arg0 == NULL) {
        var_r0 = 0;
    } else {
        var_r0 = arg0->f_004;
    }
    if (var_r0 == 0) {
        fn_801E0538((u32) lbl_8021BDAC);
        arg1->f_000 = 0;
        arg2->f_000 = 1;
        return;
    }
    if (fn_801DA7D4(arg0->f_040, (s32) arg1, (s32) arg2) != 0) {
        fn_801E3E14(-0x135U);
        fn_801E0538((u32) lbl_8021BDD8);
        arg1->f_000 = 0;
        arg2->f_000 = 1;
    }
    if ((s32) arg1->f_000 < 0) {
        arg1->f_000 = 0;
        arg2->f_000 = 1;
    }
}
