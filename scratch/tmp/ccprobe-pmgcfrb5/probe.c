void f1(int *p, unsigned n) { u32 m; u32 i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f2(int *p, unsigned n) { u32 m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f3(int *p, unsigned n) { u32 m; m = (u32)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f4(int *p, unsigned n) { s32 m; u32 i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f5(int *p, unsigned n) { s32 m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f6(int *p, unsigned n) { s32 m; m = (s32)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f7(int *p, unsigned n) { u16 m; u32 i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f8(int *p, unsigned n) { u16 m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f9(int *p, unsigned n) { u16 m; m = (u16)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f10(int *p, unsigned n) { s16 m; u32 i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f11(int *p, unsigned n) { s16 m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f12(int *p, unsigned n) { s16 m; m = (s16)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f13(int *p, unsigned n) { u8 m; u32 i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f14(int *p, unsigned n) { u8 m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f15(int *p, unsigned n) { u8 m; m = (u8)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f16(int *p, unsigned n) { s8 m; u32 i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f17(int *p, unsigned n) { s8 m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f18(int *p, unsigned n) { s8 m; m = (s8)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
