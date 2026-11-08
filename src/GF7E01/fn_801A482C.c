#include "types.h"

typedef struct S_fn_801A482C_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 pad_008[0x88];
    s32 f_090;
} S_fn_801A482C_0;
extern s32 fn_80198050(void *);
extern s32 fn_80198074(u32);
extern s32 fn_801980A8(void *);
extern void fn_80197F30(void *);
extern void fn_801981C8(void *, s32);
extern void fn_801981D0(void *, s32);
extern void fn_801981D8(void *, s32);
extern void fn_801981E0(void *, s32, s32);
extern void fn_801981F4(void *, s32);
extern void fn_801A46A0(s32, s32, s32, s32);

void fn_801A482C(S_fn_801A482C_0 *arg0) {
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r31;
    s32 temp_r4;

    temp_r29 = arg0->f_004;
    temp_r28 = fn_801980A8((void *) temp_r29);
    temp_r27 = fn_80198074((u32) temp_r29);
    temp_r31 = fn_80198050((void *) temp_r29);
    fn_80197F30((void *) temp_r29);
    fn_801981D0((void *) temp_r29, 0);
    temp_r4 = temp_r31 - temp_r28;
    arg0->f_090 = temp_r4;
    fn_801981D8((void *) temp_r29, temp_r4);
    fn_801981C8((void *) temp_r29, temp_r27);
    fn_801981F4((void *) temp_r29, temp_r28);
    fn_801981E0((void *) temp_r29, (s32) fn_801A46A0, (s32) arg0);
}
