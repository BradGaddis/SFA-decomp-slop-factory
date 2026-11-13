#include "types.h"
void h(u32, u32);
void k(void);
void f1(u32 a0, u32 a1, u32 a2) {
    if (a2 < 0x800) goto end;
    if (a1 == 0) { return; } else { h(a0, a1); k(); }
end:;
}
void f2(u32 a0, u32 a1, u32 a2) {
    if (a2 < 0x800) return;
    if (a1 != 0) { h(a0, a1); k(); return; }
    return;
}
void f3(u32 a0, u32 a1, u32 a2) {
    if (a2 >= 0x800U) {
        if (a1 == 0) { goto end; }
        h(a0, a1); k();
    }
end:;
}
void f4(u32 a0, u32 a1, u32 a2) {
    if (a2 < 0x800U) goto end;
    if (a1) { h(a0, a1); k(); }
    else { goto end; }
end:;
}
