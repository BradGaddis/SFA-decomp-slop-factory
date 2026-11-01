#include "types.h"

/* Two 21-entry sine/cosine tables built at start-up: entry i holds the
 * unit-circle sample at i*65536/20 in 16.16 fixed point, so the last entry is
 * exactly one full turn (0x10000).  Both fills are written out - mwcc's loop
 * unroller refuses any loop that contains a call (`IsLoopUnrollable:No due to
 * LP_LOOP_HAS_CALLS`), so the shipped translation unit spells the twenty-one
 * samples explicitly. */
__declspec(section ".data") extern f32 lbl_8025AD58[21];
__declspec(section ".data") extern f32 lbl_8025ADAC[21];

extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);

void fn_800E34B0(void);

__declspec(section ".ctors") static void (*const ctor_800E34B0)(void) = fn_800E34B0;

#define A(i) lbl_8025AD58[i] = fn_8015EFD0((i) * 65536 / 20)
#define B(i) lbl_8025ADAC[i] = fn_8015F068((i) * 65536 / 20)

void fn_800E34B0(void) {
    A(0);
    A(1);
    A(2);
    A(3);
    A(4);
    A(5);
    A(6);
    A(7);
    A(8);
    A(9);
    A(10);
    A(11);
    A(12);
    A(13);
    A(14);
    A(15);
    A(16);
    A(17);
    A(18);
    A(19);
    A(20);
    B(0);
    B(1);
    B(2);
    B(3);
    B(4);
    B(5);
    B(6);
    B(7);
    B(8);
    B(9);
    B(10);
    B(11);
    B(12);
    B(13);
    B(14);
    B(15);
    B(16);
    B(17);
    B(18);
    B(19);
    B(20);
}
