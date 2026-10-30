#include "types.h"

extern u8* lbl_9_bss_260;
extern u8 lbl_9_bss_300[];
extern u8 lbl_802B2900[];
extern s8 lbl_80386148;
extern char lbl_9_rodata_70[];
extern char lbl_9_rodata_88[];
extern char lbl_9_rodata_98[];
extern char lbl_9_rodata_AC[];
extern char lbl_9_rodata_BC[];
extern const f32 lbl_9_rodata_CC;

void* fn_8003D1D4(void* pool, u32 a, u32 b, u32 c);
void fn_8001A8AC(void);
void fn_80016FA8(void);
void fn_8017A6A8(void);
void fn_80018960(void);
void fn_80067F84(void);
void fn_8005760C(void);
void fn_80044770(void);
void fn_800714F8(void);
void fn_80071E58(void);
void fn_800A984C(void);
void fn_800B1578(void);
u32 fn_80017B64(void);
void fn_801F7320(void* p, char* fmt, ...);
void fn_800C4AF0(void* p);
s32 fn_8001A128(void);
u32 fn_80194654(void* p, u32 a, u32 b, u32 c, u32 d);
u32 fn_801952E4(void);
void fn_80194930(u32 a);
void fn_8001A884(s32 when, void* p, u32 a, void* fn);
void fn_9_61C(void);
void fn_9_42C(void);
void fn_800A92F4(void);

void* fn_9_170(u32 id) {
    u8* self = fn_8003D1D4(lbl_802B2900, id, -1, 0x50);
    u32 init;
    u32 span;
    s32 i;
    s32 v;

    if (self != NULL) {
    *(u32*)(self + 0x1C) = (u32)lbl_9_rodata_70;
    lbl_80386148 = 1;
    fn_8001A8AC();
    fn_80016FA8();
    fn_8017A6A8();
    fn_80018960();
    fn_80067F84();
    fn_8005760C();
    fn_80044770();
    fn_800714F8();
    fn_80071E58();
    fn_800A984C();
    fn_800B1578();
    init = fn_80017B64();
    *(s32*)(lbl_9_bss_260 + 0xD4) = init;
    if (lbl_80386148 != 0) {
        v = *(s32*)(lbl_9_bss_260 + 0xE0);
        fn_801F7320(lbl_9_bss_300, lbl_9_rodata_88, v / 2 + 1);
        fn_800C4AF0(lbl_9_bss_300);
    } else {
        i = 0;
        do {
            v = *(s32*)(lbl_9_bss_260 + 0xE0);
            if (v % 2 != 0) {
                fn_801F7320(lbl_9_bss_300 + i * 0x20, lbl_9_rodata_98,
                            lbl_9_rodata_AC, v / 2 + 1, i + 1);
            } else {
                fn_801F7320(lbl_9_bss_300 + i * 0x20, lbl_9_rodata_BC,
                            lbl_9_rodata_AC, v / 2 + 1, i + 1);
            }
            i++;
        } while (i < 3);
        init = fn_80194654(lbl_9_bss_300, 1, 0, 0, 0);
        span = fn_801952E4();
        fn_80194930(init);
        *(s32*)(lbl_9_bss_260 + 0xD8) = *(s32*)(lbl_9_bss_260 + 0xD4) + span;
        fn_8001A884(*(s32*)(lbl_9_bss_260 + 0xD4), lbl_9_bss_300, 0x7A1200, fn_9_61C);
        fn_8001A884(*(s32*)(lbl_9_bss_260 + 0xD8), lbl_9_bss_300 + 0x20, 0x7A1200, fn_9_61C);
        fn_8001A884(*(s32*)(lbl_9_bss_260 + 0xD8), lbl_9_bss_300 + 0x40, 0x7A1200, fn_9_61C);
    }
    init = fn_8001A128();
    *(s32*)(self + 0x3C) = init;
    *(s32*)(self + 0x38) = init;
    *(f32*)(self + 0x44) = lbl_9_rodata_CC;
    *(s32*)(self + 0x40) = 0x1E;
    *(s16*)(self + 0x4C) = 1;
    *(s16*)(self + 0x4A) = 1;
    *(u32*)(self + 0x20) = (u32)fn_9_42C;
    *(u32*)(self + 0x2C) = (u32)fn_800A92F4;
    *(u16*)(self + 0x6) |= 1;
    }
    return self;
}
