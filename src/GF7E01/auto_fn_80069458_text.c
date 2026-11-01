#include "types.h"

typedef struct {
    u8 pad0[0x30];
    f32 x;
    f32 y;
    f32 z;
} L;

extern void *lbl_80385DD0;
extern f32 lbl_8022A498[];
extern f32 *lbl_80385190;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E5C;

extern void fn_80015A30(L *, s32);
extern void fn_8015D214(L *);
extern void fn_8016106C(s32, s32);
extern void fn_801621B0(s32, f32);
extern void fn_80177604(void);
extern void fn_801775E4(void);

void fn_80069458(s32 a, s32 b) {
    L l __attribute__((aligned(16)));
    s16 *tbl;
    s16 *p;

    switch (a) {
    case 1:
        switch (b) {
        case 2:
        case 3:
            if (lbl_80385DD0 != 0) {
                tbl = *(s16 **)lbl_80385DD0;
                p = (s16 *)((u8 *)tbl + b * 8);
                fn_80015A30(&l, b);
                l.x = lbl_8022A498[3];
                l.y = lbl_8022A498[4];
                l.z = lbl_8022A498[5];
                switch (p[2]) {
                case 0:
                    l.x = lbl_80385190[0] * lbl_80387DE8 + l.x;
                    l.z = lbl_80385190[2] * lbl_80387DE8 + l.z;
                    break;
                case 1:
                    l.x = lbl_80385190[0] * lbl_80387DE8 + l.x;
                    l.y = lbl_80385190[1] * lbl_80387DE8 + l.y;
                    l.z = lbl_80385190[2] * lbl_80387DE8 + l.z;
                    break;
                }
                fn_8015D214(&l);
                fn_8016106C(p[0], 3);
                fn_801621B0(p[0], lbl_80387E5C);
                if ((p[3] & 0x10) == 0) {
                    fn_80177604();
                    fn_801775E4();
                }
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    }
}
