#include "types.h"
extern f32 lbl_A;
void f(f32 *p, int b) { if (b) { *p = lbl_A; } }
