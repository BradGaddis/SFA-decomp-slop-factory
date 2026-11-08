#include "types.h"

extern const f32 lbl_19_rodata_AC[];

extern void fn_8015983C(u32);
extern void fn_80157A30(u32);
extern void GXSetNumTevStages(u32);
extern void fn_8015ACEC(u32);
extern void fn_8015B8F0(u32, u32, u32, u32);
extern void fn_801571C0(void);
extern void fn_80156D74(u32, u32);
extern void fn_801571F8(u32, u32, u32, u32, u32);
extern void fn_80159B4C(void *, void *, u32, u32, u32, u32, u32, u32);
extern void fn_80159D98(void *, u32, u32, f32, f32, f32, u32, u32, u32);
extern void fn_8015A098(void *, u32);
extern void fn_801577B0(u32, u32, u32, u32, u32, u32);
extern void fn_8015A288(u32, u32, u32, u32);
extern void fn_8015A304(u32, u32, u32);
extern void fn_8015AD10(u32);
extern void fn_8015B244(u32, u32, u32, u32);
extern void fn_8015ADB0(u32, u32);
extern void fn_8015B174(u32, u32, u32, u32, u32);
extern void fn_801583D8(u32, u32, u16);

void fn_19_4DE0(u8 *arg0, void *arg1) {
    u32 tex[8];
    u32 cur;
    u32 idx;
    u32 n;
    u8 *p;
    u32 m;
    u8 *e;
    u8 *fp;
    f32 z;

    fn_8015983C(0);
    fn_80157A30(1);
    GXSetNumTevStages(1);
    fn_8015ACEC(0);
    fn_8015B8F0(2, 4, 5, 3);
    fn_801571C0();
    fn_80156D74(9, 1);
    fn_80156D74(0xD, 1);
    fn_801571F8(0, 9, 0, 3, 0);
    fn_801571F8(0, 0xD, 1, 2, 8);
    fn_80159B4C(tex, arg1, 0x100, 0xE4, 1, 0, 0, 0);
    z = lbl_19_rodata_AC[0];
    fn_80159D98(tex, 0, 0, z, z, z, 0, 0, 0);
    fn_8015A098(tex, 0);
    fn_801577B0(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8015A288(0, 1, 0x100, 0x100);
    fn_8015A304(0, 0, 0);
    fn_8015AD10(0);
    fn_8015B244(0, 0, 0, 0xFF);
    fn_8015ADB0(0, 3);
    fn_8015B174(4, 0, 0, 7, 0);
    n = 0;
    cur = (u32)n;
    p = arg0 + 0x100;
    idx = 8;
    for (m = 0; m < 0x74; m++) {
        s32 x;

        x = p[0xAB9] & 0x14;
        if ((x != cur) && !((x == 0) && (cur == 4)) && !((x == 4) && (cur == 0))) {
            if (n & 1) {
                e = arg0 + n++;
                e[0x60] = idx - e[0x5F];
            }
            if (p[0xAB9] & 0x10) {
                arg0[0x60 + n] = idx;
                n += 1;
            }
            cur = p[0xAB9] & 0x14;
        }
        x = p[0xAD9] & 0x14;
        idx += 1;
        if ((x != cur) && !((x == 0) && (cur == 4)) && !((x == 4) && (cur == 0))) {
            if (n & 1) {
                e = arg0 + n++;
                e[0x60] = idx - e[0x5F];
            }
            if (p[0xAD9] & 0x10) {
                arg0[0x60 + n] = idx;
                n += 1;
            }
            cur = p[0xAD9] & 0x14;
        }
        p += 0x40;
        idx += 1;
    }
    if (n & 1) {
        arg0[0x60 + n] = idx - arg0[0x5F + n];
        n += 1;
    }
    if (n != 0) {
        u32 i;
        u32 h;
        u32 w;
        u32 c;

        fn_801583D8(0x80, 0, (u16) (n << 1));
        i = 0;
        for (m = 0; m < ((n + 1) >> 1); m++) {
            fp = arg0 + i;
            h = fp[0x60];
            c = ((arg0[0xAB9 + ((h & 0xFF) << 5)] & 0x14) == 0x10) ? 8 : 0;
            w = c + 0x80;
            *(volatile s16 *) 0xCC008000 = w;
            *(volatile s16 *) 0xCC008000 = -0x80 - h;
            *(volatile s16 *) 0xCC008000 = c;
            *(volatile s16 *) 0xCC008000 = fp[0x60] - 8;
            *(volatile s16 *) 0xCC008000 = 0x180;
            *(volatile s16 *) 0xCC008000 = -0x80 - fp[0x60];
            *(volatile s16 *) 0xCC008000 = 0x100;
            *(volatile s16 *) 0xCC008000 = fp[0x60] - 8;
            *(volatile s16 *) 0xCC008000 = 0x180;
            *(volatile s16 *) 0xCC008000 = -0x80 - fp[0x60] - fp[0x61];
            *(volatile s16 *) 0xCC008000 = 0x100;
            *(volatile s16 *) 0xCC008000 = fp[0x60] + (fp[0x61] - 8);
            *(volatile s16 *) 0xCC008000 = w;
            *(volatile s16 *) 0xCC008000 = -0x80 - fp[0x60] - fp[0x61];
            *(volatile s16 *) 0xCC008000 = c;
            *(volatile s16 *) 0xCC008000 = fp[0x60] + (fp[0x61] - 8);
            i += 2;
        }
    }
}
