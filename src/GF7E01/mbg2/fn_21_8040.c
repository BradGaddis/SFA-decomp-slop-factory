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

/* Head of the .rodata block at lbl_21_rodata_E8, laid out by the sibling units
 * of this translation unit: 32768.0f, 0.5f, 1000.875f, bias at +0x10.  Pinned
 * to .data so it contributes no .text and is deleted with the pool. */
__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}

s32 fn_21_8020(u16 arg) {
    f32 a;
    f32 b;

    if (arg == 0) {
        return 0;
    }
    a = lbl_21_data_7748[0];
    b = 0.0625f;
    return fn_801EFB1C(32768.0f * (a * b / (f32) ((s32) arg + 1) / 1000.875f));
}

__declspec(section ".text") static const u8 pad[4] = {0};
