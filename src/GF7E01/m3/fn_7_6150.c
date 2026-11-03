#include "types.h"

typedef struct Head {
    u32 unk0;
} Head;

typedef struct Obj {
    u8   pad00[0x58];
    u32* unk58;
    u8   pad5C[0x4A];
    s8   unkA6;
    u8   padA7;
    s8   unkA8;
    u8   padA9[0x1C8];
    s8   unk271;
    u8   pad272[0x5A];
    Head* unk2CC;
} Obj;

typedef struct Tbl {
    u8 pad00[0x140];
    u8 count;
} Tbl;

extern Tbl lbl_802A2B60;
extern u8  lbl_7_data_954;
extern const f32 lbl_7_rodata_280;
extern const f32 lbl_7_rodata_284;

void fn_8009FA0C(void*);
void fn_800B3B38(void*, s32, s32, u32, s32, s32, s32, f32, f32);

void fn_7_6150(Obj* o) {
    s32 i;

    if (o->unk2CC == NULL || o->unk2CC->unk0 == 0) {
        return;
    }
    if (o->unkA8 != 0) {
        for (i = 0; i < 5; i++) {
            u8* base;
            u32* ptr;
            u8 flag;
            s8 v;

            flag = 0;
            v = o->unk271;
            if (v >= 0) {
                base = (u8*)&lbl_7_data_954 + lbl_802A2B60.count * 0x18;
                ptr = *(u32**)(base + 4 + o->unkA6 * 4);
                if (i + 1 == ((u8*)ptr)[v * 4 + 2]) {
                    flag = 1;
                }
            }
            fn_800B3B38(flag ? o->unk58 : NULL, i + 1, 0, 0x10100020 + i,
                        0x44, 0x4A, 1, lbl_7_rodata_280, lbl_7_rodata_284);
        }
    }
    fn_8009FA0C(o);
}
