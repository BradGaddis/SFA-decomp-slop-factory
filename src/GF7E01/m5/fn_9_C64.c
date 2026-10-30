#include "types.h"

extern u8 lbl_9_bss_0[];
extern u8 lbl_802B2900[];
extern const f32 lbl_9_rodata_E8;
extern const f32 lbl_9_rodata_EC;
extern const f32 lbl_9_rodata_F0;

void fn_801803D0(u32 id, f32 a, f32 b, f32 c);
void fn_800B0E68(u32 a);
void fn_8018D130(void);
void fn_80196694(u32 a);
void fn_8_4E5C(void* p);
void fn_8017B3E8(u32 a);
void fn_80160030(s32 a);
void fn_800B0424(void* p, u32 a);
void fn_80177900(u32 a, u32 b);
void fn_8003CE84(void* p, void* q);
void fn_8003CFD0(void* p, void* q);

void fn_9_C64(u8* obj) {
    u8* base = lbl_9_bss_0;
    s32 i;
    u32 v;
    void* list;

    fn_801803D0(0x1555, lbl_9_rodata_E8, lbl_9_rodata_EC, lbl_9_rodata_F0);
    fn_800B0E68(0);
    fn_8018D130();
    fn_80196694(0x10020000);
    fn_80196694(0x10020000);
    if (*(u32*)(obj + 0xBC) != 0) {
        fn_8_4E5C(*(void**)(obj + 0xBC));
        *(u32*)(obj + 0xBC) = 0;
    }
    fn_8017B3E8(0xFA);
    fn_80160030(*(s32*)(obj + 0xC0));
    fn_80160030(*(s32*)(base + 0x268));
    fn_80160030(*(s32*)(base + 0x26C));
    for (i = 0; i < 10; i++) {
        list = *(void**)(base + 0x260);
        v = ((u32*)list)[0x65 + i];
        if (v != 0) {
            fn_800B0424((void*)v, 0);
        }
    }
    fn_80177900(1, 2);
    if (*(u32*)(obj + 0x3C) != 0) {
        fn_8003CE84(lbl_802B2900, *(void**)(obj + 0x3C));
        fn_8003CFD0(lbl_802B2900, *(void**)(obj + 0x3C));
    }
}
