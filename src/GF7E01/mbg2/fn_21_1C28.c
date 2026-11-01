#include "types.h"

typedef struct {
    u8 pad0[0x1C];
    u8 unk1C;
} Arg1;

typedef struct {
    u8 pad0[0xC62];
    u8 unkC62[2];
    u8 padC64[7];
    u8 unkC6B[3];
    u8 padC6E[0x62A];
    u32 unk1298;
    u32 unk129C;
    u8 pad12A0[0x29];
    u8 unk12C9;
    u8 pad12CA[0x124];
    u8 unk13EE;
    u8 unk13EF;
    u8 pad13F0[8];
    u32 unk13F8;
} Obj;

extern u8 lbl_21_data_72C0[];
extern u8 lbl_21_data_72C4[];

extern s32 fn_21_9360(s32);
extern void fn_21_94E0(u32);
extern void fn_21_9500(u32);
extern void lbl_21_text_1E04(void *, void *);
extern s32 memcmp(const void *, const void *, u32);
extern void *memcpy(void *, const void *, u32);
extern void fn_8012D470(void);

void fn_21_1C28(Arg1 *a, Obj *p, u32 flags) {
    u32 f31 = flags & 0x1000;
    u32 f30 = flags & 0x400;
    s32 v;

    p->unk13F8 = flags;
    for (;;) {
        if (f31 == 0) {
            v = fn_21_9360(0x4015);
            p->unk13EE = (p->unk13EE & 0xC0) | v;
            if (a->unk1C != 1) {
                p->unk13EF = 0xC0;
                p->unk13EE &= 0xC0;
            } else {
                p->unk13EF = 0xFF;
            }
            fn_21_94E0(p->unk1298 + 0xC000);
            fn_21_9500(p->unk129C + 0xE000);
        }
        lbl_21_text_1E04(a, p);
        if (memcmp(p->unkC6B, lbl_21_data_72C0, 3) == 0) {
            memcpy(p->unkC62, lbl_21_data_72C4, 2);
        }
        if (f30 != 0) {
            break;
        }
        if ((p->unk12C9 & 0x2) != 0) {
            break;
        }
    }
    fn_8012D470();
}
