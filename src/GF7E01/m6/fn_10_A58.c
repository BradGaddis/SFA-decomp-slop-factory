#include "types.h"

extern u8* lbl_10_bss_0;
extern u8 lbl_802B2900[];
extern char lbl_10_rodata_438[];
extern const f32 lbl_10_rodata_448;
extern const f32 lbl_10_rodata_44C;
extern const f32 lbl_10_rodata_450;

void fn_800B14B4(u32 a);
void fn_80194654(char* name, u32 a, u32 b, u32 c, u32 d);
void fn_801803D0(u32 id, f32 a, f32 b, f32 c);
void fn_80196694(u32 a);
void fn_8017B47C(u32 a);
void fn_80160030(s32 a);
void fn_800B0424(void* p, u32 a);
void fn_8003CE84(void* p, void* q);
void fn_8003CFD0(void* p, void* q);
void fn_8001CDD0(void);

void fn_10_A58(u8* obj) {
    u32 i;
    u32 offset;

    fn_800B14B4(0);
    fn_80194654(lbl_10_rodata_438, 0, 0, 0, 0);
    fn_801803D0(0x1555, lbl_10_rodata_448, lbl_10_rodata_44C, lbl_10_rodata_450);
    *(s32*)(*(u32*)(obj + 0x10) + 0x38) = 1;
    fn_80196694(0x10020000);
    fn_80196694(0x10020000);
    fn_8017B47C(0xFA);
    fn_80160030(*(s32*)(obj + 0x23C));
    fn_80160030(*(s32*)(obj + 0x1F4));
    fn_80160030(*(s32*)(obj + 0x1F8));
    i = 0;
    offset = 0;
    while (i < *(u32*)(obj + 0x124)) {
        fn_800B0424((void*)((u32*)lbl_10_bss_0)[0x4C + i], 0);
        offset += 4;
        i++;
    }
    fn_8003CE84(lbl_802B2900, *(void**)(obj + 0x48));
    fn_8003CFD0(lbl_802B2900, *(void**)(obj + 0x48));
    fn_8003CE84(lbl_802B2900, *(void**)(obj + 0x3C));
    fn_8003CFD0(lbl_802B2900, *(void**)(obj + 0x3C));
    fn_8003CE84(lbl_802B2900, *(void**)(obj + 0x40));
    fn_8003CFD0(lbl_802B2900, *(void**)(obj + 0x40));
    fn_8003CE84(lbl_802B2900, *(void**)(obj + 0x38));
    fn_8003CFD0(lbl_802B2900, *(void**)(obj + 0x38));
    fn_8001CDD0();
}
