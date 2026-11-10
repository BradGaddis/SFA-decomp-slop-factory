#include "types.h"

extern "C" {

typedef struct { s32 x, y, z; } S3;
typedef struct { f32 x, y, z; } F3;

extern u32 fn_8015D1C4();
extern u32 fn_800FACA8(f32 *, u32 *, u32 *, u32 *);
extern u32 fn_8015D840(f32, f32, f32);
extern u32 fn_800FB840(s32 *);
extern u32 fn_8015D25C(u32 *);
extern u32 fn_800159AC(u32 *, u32 *);
extern u32 fn_8008C92C(f32 *, u32 *, u32 *, u32 *, u32, u32, u32);

u32 fn_80105644(u8 *arg0) {
    F3 vec __attribute__((aligned(16)));
    S3 pos;

    fn_8015D1C4();
    M2C_FIELD(arg0, s32 *, 0x90) += M2C_FIELD(arg0, s32 *, 0x140);
    M2C_FIELD(arg0, s32 *, 0x94) += M2C_FIELD(arg0, s32 *, 0x144);
    M2C_FIELD(arg0, s32 *, 0x98) += M2C_FIELD(arg0, s32 *, 0x148);
    vec.x = M2C_FIELD(arg0, f32 *, 0x80);
    vec.y = M2C_FIELD(arg0, f32 *, 0x84);
    vec.z = M2C_FIELD(arg0, f32 *, 0x88);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x151) == 0) {
        goto block_2;
    }
    fn_800FACA8(&vec.x, (u32 *) (arg0 + 0x154), (u32 *) (arg0 + 0x160), (u32 *) (arg0 + 0x170));
block_2:
    fn_8015D840(vec.x, vec.y, vec.z);
    *(u64 *) &pos = *(u64 *) (arg0 + 0x90);
    pos.z = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB840(&pos.x);
    fn_8015D25C((u32 *) (arg0 + 0x40));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1B0) == 0) {
        goto block_4;
    }
    fn_800159AC((u32 *) (arg0 + 0xF0), (u32 *) (arg0 + 0x40));
block_4:
    return fn_8008C92C(&vec.x, (u32 *) (arg0 + 0x1D0), (u32 *) (arg0 + 0x1E8), (u32 *) (arg0 + 0x1C0), 0, 6, 0);
}

}
