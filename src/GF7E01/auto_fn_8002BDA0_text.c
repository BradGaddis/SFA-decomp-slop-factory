#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;
extern f32 lbl_8038724C;

extern void fn_800D31D8(void *, s32);
extern void fn_800D335C(void *, s32, s32, s32, void *, s32, s32, s32, f32);
extern void fn_8003CFD0(void *, void *);
extern void fn_8015E8DC(void *, void *, f32);
extern void fn_8015D1C4(void);
extern void fn_8015D2A4(u32);
extern void fn_8015D484(u32);
extern void fn_8015D660(u32);
extern void fn_8015EAE8(void *, void *);

void fn_8002BDA0(u32 arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))

    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) (M2C_FIELD(arg0, f32 *, 0xFC) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0xFC) < lbl_803871EC)) {
        goto block_2;
    }
    fn_800D31D8((void *) (arg0 + 0x12C), 1);
    fn_800D335C((void *) &arg_sp10, 0, 0, 0x17, (void *) (arg0 + 0x80), 0, 0, 1,
                lbl_80387200);
    fn_8003CFD0((void *) &lbl_802B2900, (void *) arg0);
    return;
block_2:
    M2C_FIELD(arg0, f32 *, 0xF4) =
        (f32) (M2C_FIELD(arg0, f32 *, 0xF4) - (lbl_8038724C * lbl_80385B08));
    fn_8015E8DC(&arg_sp20, (void *) (arg0 + 0xF0), lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp24);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp28);
    fn_8015D1C4();
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x120));
    fn_8015D484(M2C_FIELD(arg0, u32 *, 0x124));
    fn_8015D660(M2C_FIELD(arg0, u32 *, 0x128));
    fn_8015EAE8((void *) (arg0 + 0x110), (void *) (arg0 + 0x110));
    fn_8015EAE8((void *) (arg0 + 0x100), (void *) (arg0 + 0x100));
    return;
}
