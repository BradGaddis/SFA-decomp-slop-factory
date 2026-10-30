#include "types.h"

typedef struct { u32 x, y, z; } Vec3;

extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_800FB880(Vec3 *);
extern void fn_8015D25C(void *);
extern u32 fn_8015D214(u32);
extern void fn_8015D974(void *);
extern void fn_80025C58(void *);
extern u8 lbl_12_data_940[];

void fn_12_19368(u8 *arg0) {
    Vec3 v;

    fn_8015D1C4();
    fn_8015D840(*(f32 *) (lbl_12_data_940 + 0), *(f32 *) (lbl_12_data_940 + 4),
                *(f32 *) (lbl_12_data_940 + 8));
    v = *(Vec3 *) (arg0 + 0x90);
    fn_800FB880(&v);
    fn_8015D25C(arg0 + 0x40);
    fn_8015D214(*(u32 *) (arg0 + 0x150));
    fn_8015D974(arg0 + 0x40);
    fn_8015D25C(arg0 + 0x40);
    if (*(u16 *) (arg0 + 6) & 2) {
        fn_80025C58(arg0);
    }
}
