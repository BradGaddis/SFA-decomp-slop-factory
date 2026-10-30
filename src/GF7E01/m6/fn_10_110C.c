#include "types.h"

extern u8* lbl_10_bss_0;
extern f32 lbl_10_rodata_42C;

void fn_8015CD34(void);
void fn_8015D974(void* p);
void fn_8015CD98(void);
u32 fn_801EFB1C(f32 x);
f32 fn_8015F068(u32 x);
void fn_801622C8(f32 a, u32 id, s32 flag, void* pint, void* pfloat, u32 z0, u32 z1);
void fn_80162108(u32 id);

void fn_10_110C(s32 id, u8* obj, s32 state) {
    s32 codes[16];
    f32 values[16];

    switch (id) {
    case 0x1F67:
        if (state == 0) {
            fn_8015CD34();
            fn_8015D974(obj + 0x1C0);
            codes[0] = 0x1F66;
            values[0] = fn_8015F068((((u32)fn_801EFB1C(*(f32*)(lbl_10_bss_0 + 0xA8)) % 30) << 16) / 30);
            fn_801622C8(lbl_10_rodata_42C, 0x1F65, 1, &codes[0], &values[0], 0, 0);
            fn_8015CD98();
        }
        if (state == 1) {
            fn_8015CD34();
            fn_8015D974(obj + 0x600);
            fn_80162108(0x1FA2);
            fn_8015CD98();
        }
        break;
    }
}
