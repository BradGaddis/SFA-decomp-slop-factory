#include "types.h"

typedef struct S_auto_fn_800F842C_text_0 {
    u8 pad_000[0x80];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    s32 f_094;
    s32 f_098;
    u8 pad_09C[0xD4];
    s32 f_170;
    s32 f_174;
    s32 f_178;
    u8 pad_17C[0x20];
    f32 f_19C;
    u8 f_1A0;
    u8 f_1A1;
    u8 pad_1A2[0x4A];
    s32 f_1EC;
    u8 pad_1F0[0x20];
    s32 f_210;
    u8 pad_214[0x20];
    f32 f_234;
    u8 pad_238[0x1C];
    s32 f_254;
} S_auto_fn_800F842C_text_0;
extern void fn_800159AC();
extern void fn_80016388();
extern void fn_80016560();
extern void fn_8008C92C();
extern void fn_800F8840();
extern void fn_800F8A7C();
extern void fn_800F8C48();
extern void fn_800FA77C();
extern void fn_800FA9E0();
extern void fn_800FACA8();
extern void fn_800FB8C0();
extern void fn_800FE83C();
extern void fn_8015D1C4();
extern void fn_8015D25C();
extern void fn_8015D840();
extern const f32 lbl_80389BA8;

void fn_800F842C(S_auto_fn_800F842C_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp14 (*(s32 *)(sp_frame + 0x4))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))

    s32 temp_r0_3;
    s32 temp_r4;
    u8 temp_r0;
    u8 temp_r0_2;

    fn_80016560(6, 1, -1);
    fn_8015D1C4();
    temp_r0 = arg0->f_1A0;
    if ((s8) temp_r0 != 1) {
        if ((s8) temp_r0 < 1) {
            if ((s8) temp_r0 < 0) {
                goto block_6;
            }
            fn_800F8C48((s32) arg0);
        } else if ((s8) temp_r0 < 3) {
            fn_800F8840((u32) arg0);
        } else {
            goto block_6;
        }
    } else {
block_6:
        fn_800F8A7C(arg0->pad_000);
    }
    temp_r0_2 = arg0->f_1A1;
    if ((s8) temp_r0_2 != 2) {
        if ((s8) temp_r0_2 < 2) {
            if ((s8) temp_r0_2 != 0) {
                if ((s8) temp_r0_2 < 0) {
                    goto block_16;
                }
            } else {
                goto block_16;
            }
        } else if ((s8) temp_r0_2 < 4) {
            fn_800FA77C((s32) &arg0->f_090, arg0->f_234);
        } else {
block_16:
            temp_r0_3 = arg0->f_1EC;
            if (temp_r0_3 == 0) {
                arg0->f_098 += (s32) arg0->f_178 / (s32) arg0->f_210;
                arg0->f_090 += (s32) arg0->f_170 / (s32) arg0->f_210;
                arg0->f_094 += (s32) arg0->f_174 / (s32) arg0->f_210;
            } else if (temp_r0_3 == 1) {
                arg0->f_098 -= (s32) arg0->f_178 / (s32) arg0->f_210;
                arg0->f_090 -= (s32) arg0->f_170 / (s32) arg0->f_210;
                arg0->f_094 -= (s32) arg0->f_174 / (s32) arg0->f_210;
            }
        }
    } else {
        fn_800FA9E0((s32) &arg0->f_090, (s32) &arg0->pad_09C[0x94], (s32) &arg0->pad_09C[0xB4], (s32) &arg0->pad_09C[0xC4], (s32) &arg0->pad_09C[0xA4], arg0->f_234);
        arg0->f_090 = 0;
        arg0->f_098 = 0;
    }
    fn_800FE83C(arg0->f_094, 0x1E, arg0->f_080, lbl_80389BA8, arg0->f_088);
    arg_sp20 = arg0->f_080;
    arg_sp24 = arg0->f_084;
    arg_sp28 = arg0->f_088;
    fn_800FACA8(&arg_sp20, &arg0->pad_1A2[2], &arg0->pad_1A2[0xE], &arg0->pad_1A2[0x1E]);
    fn_8015D840(arg_sp20, arg_sp24, arg_sp28);
    fn_8015D840(lbl_80389BA8, arg0->f_19C, lbl_80389BA8);
    temp_r4 = arg0->f_090;
    arg_sp10 = temp_r4;
    arg_sp14 = arg0->f_094;
    arg_sp18 = arg0->f_098;
    fn_800FB8C0((s32) &arg_sp10, temp_r4);
    fn_8015D25C(&arg0->pad_000[0x40]);
    if ((s32) arg0->f_254 != 0) {
        fn_800159AC(&arg0->pad_09C[0x44], &arg0->pad_000[0x40]);
    }
    fn_8008C92C((s32) &arg0->f_080, (s32) (arg0 + 0x270), (s32) (arg0 + 0x288), (s32) (arg0 + 0x260), 0, 6, 0);
    fn_80016388(6, 1);
}