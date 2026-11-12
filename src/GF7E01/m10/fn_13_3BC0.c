#include "types.h"

extern s16 lbl_13_data_130[];
extern s16 lbl_13_data_138[];
extern const f32 lbl_13_rodata_35C[];
extern const f32 lbl_13_rodata_360[];

extern void fn_80070C78(u8 *, f32, f32);
extern f32 fn_80070B80(void);
extern void fn_8001FD28(u8 *);
extern void fn_8015D214(u8 *);
extern void fn_8001FCF0(u8 *);
extern void fn_80020318(u8 *);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D660(u32);
extern void fn_8015D484(u32);
extern void fn_8015D2A4(u32);
extern void fn_80162108(s32);
extern void fn_801621B0(s32, f32);
extern void fn_8015D8DC(f32, f32, f32);

void fn_13_3BC0(u8 *arg) {
    u8 *a;
    u8 *b;
    f32 t;
    f32 lim;

    a = (u8 *) arg;
    b = (u8 *) arg;

    if ((*(u8 *)(a + 5) & 0x20) != 0 && *(s32 *)(b + 0xA8) > 0) {
        fn_80070C78(b + 0x80, *(f32 *)(b + 0xEC), *(f32 *)(b + 0xF0));
        t = fn_80070B80();
        if (t <= lbl_13_rodata_360[0]) {
            return;
        }
        {
            fn_8001FD28(b);
            fn_8015D214(b + 0x40);
            if (t >= lbl_13_rodata_35C[0]) {
                fn_80162108(*(s32 *)(b + 0xA8));
            } else {
                fn_801621B0(*(s32 *)(b + 0xA8), t);
            }

            switch (*(s32 *)(a + 0x170)) {
            case 1: {
                s16 *id;
                u8 *q;
                u8 *s;
                s32 i;

                lim = lbl_13_rodata_35C[0];
                id = lbl_13_data_130;
                q = a;
                s = a + 0x1B0;
                i = 0;

                for (; i < 4; i++) {
                    fn_8015CD34();
                    fn_80020318(s);
                    fn_8015D660(*(u32 *)(q + 0x1E8));
                    fn_8015D484(*(u32 *)(q + 0x1E4));
                    fn_8015D2A4(*(u32 *)(q + 0x1E0));
                    if (t >= lim) {
                        fn_80162108(*id);
                    } else {
                        fn_801621B0(*id, t);
                    }
                    fn_8015CD98();
                    q += 0xC;
                    id++;
                    s += 0xC;
                }
                break;
            }
            case 2: {
                s16 *id;
                u8 *q;
                u8 *s;
                s32 i;

                lim = lbl_13_rodata_35C[0];
                id = lbl_13_data_138;
                q = a;
                s = a + 0x1B0;
                i = 0;

                for (; i < 2; i++) {
                    fn_8015CD34();
                    fn_80020318(s);
                    fn_8015D660(*(u32 *)(q + 0x1D8));
                    fn_8015D2A4(*(u32 *)(q + 0x1D0));
                    fn_8015D484(*(u32 *)(q + 0x1D4));
                    if (t >= lim) {
                        fn_80162108(*id);
                    } else {
                        fn_801621B0(*id, t);
                    }
                    fn_8015CD98();
                    q += 0xC;
                    id++;
                    s += 0xC;
                }
                break;
            }
            }

            fn_8001FCF0(b);
            switch (*(s32 *)(a + 0x170)) {
            case 1: {
                f32 v = *(f32 *)(a + 0x210);

                fn_8015D8DC(v, v, v);
                if (t >= lbl_13_rodata_35C[0]) {
                    fn_80162108(0x609);
                } else {
                    fn_801621B0(0x609, t);
                }
            }
            }
        }
    }
}
