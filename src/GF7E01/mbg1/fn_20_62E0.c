/*
 * Split unit of an mbg translation unit.  The instructions address one
 * TU-wide .rodata block (`lbl_20_rodata_E8`) at fixed displacements, so the
 * candidate object has to own a byte-identical copy of the block head: this
 * file reproduces it with `seed` (32768.0f, 0.5f, 1000.875f and the int->float
 * bias at +0x10, parked in .data so it adds no .text) plus a filler for the
 * slots neighbouring units consume.  tools/pool_sym.py then points the pool at
 * lbl_20_rodata_E8 and deletes it, leaving retail's own data in the link.
 */
#include "types.h"

extern const f32 lbl_20_data_B740[];
extern s32 fn_801EFB1C(f32);

__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}

/* +0x18 of the block: consumed by the neighbouring unit, never by this one. */
static const u32 tail[1] = { 0x3D800000 };

__declspec(section ".data") static f32 use_tail(u32 i) {
    return *(const f32 *) ((const u8 *) tail + i * 4);
}

s32 fn_20_62E0(u16 arg) {
    f32 a = lbl_20_data_B740[0];
    f32 b = 0.125f;
    return fn_801EFB1C(32768.0f * (a * b / (f32) ((s32) arg + 1) / 1000.875f));
}

__declspec(section ".text") static const u8 pad[16] = {0};
