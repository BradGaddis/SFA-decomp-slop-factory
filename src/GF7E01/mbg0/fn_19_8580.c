/* mbg0:fn_19_8580 */
#include "types.h"

/* ---- TU-wide .rodata:0xE8 pool, reproduced at retail's displacements ---- */
__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}

static const u32 tail[1] = { 0x3D800000 };

__declspec(section ".data") static f32 use_tail(u32 i) {
    return *(const f32 *) ((const u8 *) tail + i * 4) + 0.125f;
}
__declspec(section ".data") static f32 fill_20(f32 x) { return 0.00390625f * x; }
__declspec(section ".data") static f32 one_24(f32 x) { return (x > 1.0f) ? x : -x; }
__declspec(section ".data") static f32 fill_28(f32 x) { return -0.064103f * x; }
__declspec(section ".data") static f64 dbl_30(f64 x) { return -0.064103 - x; }
__declspec(section ".data") static f32 fill_38(f32 x) { return 4096.0f * x; }
__declspec(section ".data") static f32 fill_3C(f32 x) { return 16.0f * x; }
__declspec(section ".data") static f32 fill_40(f32 x) { return 0.9994586f * x; }
__declspec(section ".data") static f32 fill_44(f32 x) { return 127.0f * x; }
__declspec(section ".data") static f32 fill_48(f32 x) { return -127.0f * x; }
__declspec(section ".data") static f32 fill_4C(f32 x) { return 0.25f * x; }
__declspec(section ".data") static f32 fill_50(f32 x) { return 216.0f * x; }
__declspec(section ".data") static f32 fill_54(f32 x) { return 262144.0f * x; }
__declspec(section ".data") static f32 fill_58(f32 x) { return 500.4375f * x; }

extern const f32 lbl_19_data_B740[];
extern f32 fn_801EFB1C(f32 x);

f32 fn_19_8580(u32 a) {
    u16 c;
    f32 t;
    f32 u;

    c = a;
    t = lbl_19_data_B740[0] * 0.125f;
    u = (f32) (c & 0xFFFF);
    return fn_801EFB1C(32768.0f * (t / 262144.0f * u / 500.4375f));
}
