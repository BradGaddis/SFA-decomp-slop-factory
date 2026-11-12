#include "types.h"

extern M2C_UNK fn_80011CCC();             /* extern */
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern s32 fn_8015F1BC(f32, f32);
extern void fn_800139B8(s32, s32, s32, s32);
extern void fn_800138A0(s32, s32, s32, s32);
extern void fn_80180C7C(void *);
extern void fn_8013B160(u32, f32, f32, f32, f32);
extern void fn_8015B61C(u32, s32, u32);
extern void fn_80162620(s32, s32, void *);
extern void *lbl_80385190;
extern f32 lbl_80386D50;
extern f32 lbl_80386D5C;
extern const f32 lbl_80386D64;
extern f32 lbl_80386D6C;
extern const f32 lbl_80386D70;

void fn_800185E4(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    u8 sp_frame[0xC0] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x0))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x50))

    u8 *temp_r31_2;
    f32 temp_f31;
    u8 *temp_r31;
    f32 temp_f1;

    temp_r31 = lbl_80385190;
    M2C_FIELD(temp_r31, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(temp_r31, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(temp_r31, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(temp_r31, s16 *, 0xC) = (s16) M2C_FIELD(arg1, s16 *, 0);
    M2C_FIELD(temp_r31, s16 *, 0xE) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(temp_r31, s16 *, 0x10) = (s16) M2C_FIELD(arg1, s16 *, 4);
    M2C_FIELD(temp_r31, s16 *, 0x12) = (s16) arg2;
    fn_800139B8((s32) (temp_r31 + 0x2C), (s32) arg1, (s32) arg2, (s32) arg0);
    fn_800138A0((s32) (temp_r31 + 0x5C), arg1, arg2, arg0);
    fn_80011CCC(&arg_sp50, temp_r31 + 0x5C);
    fn_80180C7C(&arg_sp50);
    temp_r31_2 = lbl_80385190;
    temp_f31 = fn_8015F068((s16) M2C_FIELD(temp_r31_2, s16 *, 0x14) >> 1);
    temp_f1 = lbl_80386D50 * (lbl_80386D6C * (f32) fn_8015F1BC(temp_f31 * M2C_FIELD(temp_r31_2, f32 *, 0x20), fn_8015EFD0((s16) M2C_FIELD(temp_r31_2, s16 *, 0x14) >> 1)));
    if (temp_f1 <= lbl_80386D64) {
        return;
    }
    {
        fn_8013B160((u32) &arg_sp10, temp_f1, lbl_80386D5C / M2C_FIELD(temp_r31_2, f32 *, 0x20), lbl_80386D5C, lbl_80386D70);
        fn_8015B61C((u32) (temp_r31_2 + 0xA4), (s32) M2C_FIELD(temp_r31_2, f32 *, 0x18), (u32) &arg_sp10);
        fn_80162620(1, (s32) M2C_FIELD(temp_r31_2, f32 *, 0x24), temp_r31_2 + 0xA4);
    }
}
