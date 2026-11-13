#include "types.h"
void h(u32, u32);
void f1(u32 a0, u32 a1, u32 a2) {
    if (a2 < 0x800) goto end;
    if (a1 != 0) { h(a0, a1); } else { goto end; }
end:;
}
void f2(u32 a0, u32 a1, u32 a2) {
    if (a2 >= 0x800) {
        if (a1 != 0) { h(a0, a1); }
        else goto end;
    }
end:;
}
void f3(u32 a0, u32 a1, u32 a2) {
    if (a2 < 0x800) goto end;
    if (a1 == 0) goto end;
    h(a0, a1);
end:;
}
void f4(u32 a0, u32 a1, u32 a2) {
    if (a2 < 0x800) { goto end; }
    if (a1 == 0) { goto end; }
    h(a0, a1);
end:
    return;
}
