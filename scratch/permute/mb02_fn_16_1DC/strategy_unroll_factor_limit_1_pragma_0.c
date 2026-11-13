#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern const f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f32 lbl_16_rodata_240;
__declspec(section ".data") extern f32 lbl_16_rodata_244;
__declspec(section ".data") extern f32 lbl_16_rodata_248;
__declspec(section ".data") extern f32 lbl_16_rodata_24C;
extern f32 lbl_80385B08;

extern void fn_8015D214(void *p);
extern void fn_8015EA1C(void *dst, void *src);
extern void fn_800D335C(void *a, void *b, void *c, u32 d, void *e, u32 f, u32 g, u32 h, f32 i);
extern void fn_8009145C(u32 a, void *b, u32 c, u32 d, f32 e, f32 f);
extern void fn_800D2D78(void *a, void *b);
extern u32 fn_800203E4(u32 a);

void fn_16_1DC(u8 *arg0) {
    u8 sp_frame[44] __attribute__((aligned(16)));
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x20))

    u32 *var_r5;

    if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) < 4) {
        var_r5 = M2C_FIELD(arg0, u32 **, 0x100);
        if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(arg0, u32 *, 0x104))) {

        } else {
            var_r5 = NULL;
        }
        if (var_r5 != NULL) {
            M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) - lbl_80385B08);
            if (!(M2C_FIELD(arg0, f32 *, 0xC0) > lbl_16_rodata_23C)) {
                fn_8015D214((u8 *) var_r5 + 0x40);
                fn_8015EA1C(&arg_sp30, arg0 + ((M2C_FIELD(arg0, s32 *, 0xC8) * 0xC) + 0xD0));
                arg_sp20 = 0;
                arg_sp24 = -1;
                fn_800D335C(&arg_sp18, &arg_sp20, arg0, 0x230U, arg0 + ((M2C_FIELD(arg0, s32 *, 0xC8) * 0xC) + 0xD0), 0U, 0U, 1U, lbl_16_rodata_240);
                fn_8009145C(0x3AU, arg0 + ((M2C_FIELD(arg0, s32 *, 0xC8) * 0xC) + 0xD0), 0U, 0U, lbl_16_rodata_244, lbl_16_rodata_23C);
                arg_sp10 = arg_sp20;
                arg_sp14 = arg_sp24;
                fn_800D2D78(&arg_sp10, arg0 + 0x70);
                M2C_FIELD(arg0, f32 *, 0xC0) = (f32) ((lbl_16_rodata_24C * (f32) fn_800203E4(0x64)) + lbl_16_rodata_248);
                M2C_FIELD(arg0, s32 *, 0xC8) = (s32) (M2C_FIELD(arg0, s32 *, 0xC8) + 1);
            }
        }
    }
}
