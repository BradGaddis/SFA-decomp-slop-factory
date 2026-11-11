#include "types.h"

__declspec(section ".data") extern f32 lbl_80225890;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;
extern const f32 lbl_80387208;
extern const f32 lbl_8038720C;
extern const f32 lbl_80387210;
extern const f32 lbl_80387214;
extern const f32 lbl_80387218;
extern s32 lbl_8038B680;
extern u16 lbl_8038B684;

void *fn_8002B934(s32);
s32 fn_80031848(s32, s32, s32, s32);
void fn_800D335C(void *, void *, void *, s32, void *, void *, s32, s32, f32);
void fn_800D2EF8(void *, void *);
void fn_800D1D54(void *, s32);
void fn_800D32DC(void *, s32, f32, f32);

typedef struct {
    u32 a;
    u32 b;
} Pair;

typedef struct {
    s32 v;
    u16 w;
} Cfg;

void fn_8002B0FC(u8 *arg0) {
    Cfg sp28;
    u8 sp20[8];
    Pair sp18;
    Pair sp10;
    Pair sp8;
    s32 r29;
    u8 *r30;
    u8 flag;
    u8 *q;

    r29 = 0;
    r30 = fn_8002B934((s32) arg0);
    if (r30 == NULL) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x90) = fn_80031848(M2C_FIELD(arg0, s32 *, 0x90),
        (s32) ((lbl_8038720C * M2C_FIELD(r30, f32 *, 0x2B0)) + lbl_80387208), 0x2F8, 1);
    if (M2C_FIELD(arg0, s32 *, 0xC8) == 2) {
        if (M2C_FIELD(r30, u8 *, 0x30B) & 1) {
            r29 = 1;
        }
        lbl_80225890 = lbl_80387210;
    } else {
        if (M2C_FIELD(r30, u8 *, 0x30B) & 2) {
            r29 = 1;
        }
        lbl_80225890 = lbl_80387214;
    }
    if (r29 != 0) {
        flag = 0;
        q = (u8 *) M2C_FIELD(arg0, u32 *, 0x12C);
        if (q != NULL) {
            if (*(u32 *) q == M2C_FIELD(arg0, u32 *, 0x130)) {
                flag = 1;
            }
        }
        if (flag != 0) {
            return;
        }
        sp28.v = lbl_8038B680;
        sp28.w = lbl_8038B684;
        fn_800D335C(sp20, arg0 + 0x12C, arg0, 0x26, &lbl_80225890, &sp28, 0, 1, lbl_80387200);
        sp18.a = *(u32 *) (arg0 + 0x12C);
        sp18.b = *(u32 *) (arg0 + 0x130);
        fn_800D2EF8(&sp18, arg0 + 0x40);
        sp10.a = *(u32 *) (arg0 + 0x12C);
        sp10.b = *(u32 *) (arg0 + 0x130);
        fn_800D1D54(&sp10, 4);
    } else {
        flag = 0;
        q = (u8 *) M2C_FIELD(arg0, u32 *, 0x12C);
        if (q != NULL) {
            if (*(u32 *) q == M2C_FIELD(arg0, u32 *, 0x130)) {
                flag = 1;
            }
        }
        if (flag == 0) {
            return;
        }
        sp8.a = *(u32 *) (arg0 + 0x12C);
        sp8.b = *(u32 *) (arg0 + 0x130);
        fn_800D32DC(&sp8, 0, lbl_803871EC, lbl_80387218);
        M2C_FIELD(arg0, u32 *, 0x12C) = 0U;
        M2C_FIELD(arg0, u32 *, 0x130) = (M2C_FIELD(arg0, u32 *, 0x12C) != 0U) ?
            M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x12C), u32 *, 0) : 0xFFFFFFFFU;
    }
}
