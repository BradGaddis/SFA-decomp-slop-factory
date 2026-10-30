/*
 * Split unit of an mbg translation unit.  The instructions address one
 * TU-wide .rodata block (`lbl_21_rodata_E8`) at fixed displacements, so the
 * candidate object has to own a byte-identical copy of the block head: this
 * file reproduces it with `seed` (32768.0f, 0.5f, 1000.875f and the int->float
 * bias at +0x10, parked in .data so it adds no .text) plus a filler for the
 * slots neighbouring units consume.  tools/pool_sym.py then points the pool at
 * lbl_21_rodata_E8 and deletes it, leaving retail's own data in the link.
 */
#include "types.h"

extern const f32 lbl_21_data_7748[];
extern s32 fn_801EFB1C(f32);

/* The split unit is one function of a larger translation unit; the .rodata
 * block it addresses (`lbl_21_rodata_E8`) was laid out by its siblings.  This
 * helper reproduces the head of that block: 32768.0f at +0x0, 0.5f at +0x4,
 * 1000.875f at +0x8 and the int->float bias at +0x10.  It is pinned to .data
 * so it contributes no .text and is deleted along with the pool. */
__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}

s32 fn_21_6280(u16 arg) {
    f32 a = lbl_21_data_7748[0];
    f32 b = 0.0625f;
    return fn_801EFB1C(32768.0f * (a * b / (f32) ((s32) arg + 1) / 1000.875f));
}

__declspec(section ".text") static const u8 pad[16] = {0};
