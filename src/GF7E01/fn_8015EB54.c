#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;

u32 fn_8015EB54(f32 *arg0, f32 *arg1) {
    u8 sp_frame[0x40] __attribute__((aligned(16)));
#define arg_sp0 (*(void * *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame))

    f32 *m;
    f32 x, y, z;
    f32 t0, t1, t2, t3;
    f32 r0, r1, r2, r3;

    fn_8015D25C(&arg_sp10);
    fn_8015CDF8();
    fn_8015CE2C();

    m = (f32 *)&lbl_802FA0B0;
    y = arg1[1];
    x = arg1[0];
    z = arg1[2];

    t3 = m[7] * y;
    t0 = m[4] * y;
    t1 = m[5] * y;
    t2 = m[6] * y;
    t3 = m[3] * x + t3;
    t0 = m[0] * x + t0;
    t1 = m[1] * x + t1;
    t2 = m[2] * x + t2;
    t3 = m[11] * z + t3;
    t0 = m[8] * z + t0;
    t1 = m[9] * z + t1;
    t2 = m[10] * z + t2;
    r3 = m[15] + t3;
    r0 = m[12] + t0;
    r1 = m[13] + t1;
    r2 = m[14] + t2;

    if (r3 != 0.0f) {
        arg0[0] = r0 / r3;
        arg0[1] = r1 / r3;
        arg0[2] = r2 / r3;
    } else {
        arg0[2] = 0.0f;
        arg0[1] = 0.0f;
        arg0[0] = 0.0f;
    }

    fn_8015D214(&arg_sp10);
    return (u32)arg0;
}
