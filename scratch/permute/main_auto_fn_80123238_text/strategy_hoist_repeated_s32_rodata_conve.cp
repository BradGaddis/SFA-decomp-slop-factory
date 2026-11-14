#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800131C4(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_80014E84(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);
extern "C" M2C_UNK fn_8008C92C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80106FBC(void *);
extern "C" M2C_UNK fn_80108CD8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80108DA4(M2C_UNK);

extern "C" M2C_UNK lbl_80385760;
extern "C" f32 lbl_80385B08;
extern "C" u8 lbl_80385C90;
extern "C" const f32 lbl_8038A7F4;
extern "C" const f32 lbl_8038A80C;
extern "C" const f32 lbl_8038A850;

extern "C" u32 fn_80123238(u32 arg0, u32 arg1) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    M2C_FIELD(arg0, u16 *, 0x100) = 0x9002U;
    if ((s32) lbl_80385C90 < 2) {

    } else if (a = (s32) lbl_80385C90;   /* once, before the first call that uses it */ < 5) {
        M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 1);
    }
    M2C_FIELD(arg0, s8 *, 0x102) = (s8) M2C_FIELD(arg1, s16 *, 0xC);
    M2C_FIELD(arg0, s8 *, 0x103) = (s8) M2C_FIELD(arg1, s16 *, 0xE);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_80014E84(arg0 + 0x40, (u32) &arg_sp18, 2U, arg0 + 0x80);
    fn_8008C92C(arg0 + 0x80, arg0 + 0x1A0, arg0 + 0x1B8, arg0 + 0x190, arg0, 6U, 0U);
    M2C_FIELD(arg0, u8 *, 0xAC) = 2U;
    arg_sp10 = (s16) M2C_FIELD(arg1, s32 *, 0x20);
    arg_sp10 = (s16) M2C_FIELD(arg1, s32 *, 0x24);
    arg_sp14 = (s16) M2C_FIELD(arg1, s32 *, 0x28);
    fn_8001295C(arg0 + 0x120, (s32) &arg_sp10, (M2C_UNK)((s32) *((u8 *)&lbl_80385760 + M2C_FIELD(arg0, u8 *, 0xAC))) );
    *((s32 *) &arg_sp20) = lbl_8038A80C;
    arg_sp24 = lbl_8038A80C;
    arg_sp28 = lbl_8038A7F4;
    fn_800131C4((void *)((void *)(&arg_sp20)),(void *)((void *)(&arg_sp20)),arg0 + 0x120);
    M2C_FIELD(arg0, f32 *, 0x110) = arg_sp20;
    M2C_FIELD(arg0, f32 *, 0x114) = arg_sp24;
    M2C_FIELD(arg0, f32 *, 0x118) = arg_sp28;
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_8038A7F4;
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (lbl_80385B08 * (f32) (fn_80015AFC(3) & 3));
    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) lbl_8038A850;
    M2C_FIELD(arg0, u8 *, 0x174) = (u8) (((u8) M2C_FIELD(arg1, u8 *, 0x30) >> 6U) & 3);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x174) != 0) {
        M2C_FIELD(arg0, u8 *, 0x175) = (u8) ((u16) M2C_FIELD(arg1, u8 *, 0x30) >> 4U);
        M2C_FIELD(arg0, u8 *, 0x177) = 0U;
        M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_8038A80C;
        M2C_FIELD(arg0, void **, 0x17C) = (void *) (fn_80108CD8((s32) M2C_FIELD(arg0, u8 *, 0x175), (s32) M2C_FIELD(arg0, u8 *, 0x177)));
        M2C_FIELD(arg0, s8 *, 0x176) = fn_80108DA4((s32) M2C_FIELD(arg0, u8 *, 0x175));
        fn_80106FBC((void *)((void *)(&arg_sp30)));
        M2C_FIELD(arg0, f32 *, 0x168) = arg_sp30;
        M2C_FIELD(arg0, f32 *, 0x16C) = arg_sp34;
        M2C_FIELD(arg0, f32 *, 0x170) = arg_sp38;
        if ((void *) M2C_FIELD(arg0, void **, 0x17C) == NULL) {
            return 0U;
        }
    }
    return 1U;
}
