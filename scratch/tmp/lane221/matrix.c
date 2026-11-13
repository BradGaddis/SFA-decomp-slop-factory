void f1(int *p, unsigned n) { unsigned m; unsigned i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f2(int *p, unsigned n) { unsigned m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f3(int *p, unsigned n) { unsigned m; m = (unsigned)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f4(int *p, unsigned n) { unsigned m; m = n; m &= 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f5(int *p, unsigned n) { int m; unsigned i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f6(int *p, unsigned n) { int m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f7(int *p, unsigned n) { int m; m = (int)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f8(int *p, unsigned n) { int m; m = n; m &= 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f9(int *p, unsigned n) { unsigned short m; unsigned i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f10(int *p, unsigned n) { unsigned short m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f11(int *p, unsigned n) { unsigned short m; m = (unsigned short)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f12(int *p, unsigned n) { unsigned short m; m = n; m &= 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f13(int *p, unsigned n) { short m; unsigned i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f14(int *p, unsigned n) { short m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f15(int *p, unsigned n) { short m; m = (short)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f16(int *p, unsigned n) { short m; m = n; m &= 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f17(int *p, unsigned n) { unsigned char m; unsigned i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f18(int *p, unsigned n) { unsigned char m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f19(int *p, unsigned n) { unsigned char m; m = (unsigned char)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f20(int *p, unsigned n) { unsigned char m; m = n; m &= 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f21(int *p, unsigned n) { char m; unsigned i; m = n & 7; if (m != 0) { for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void f22(int *p, unsigned n) { char m; m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f23(int *p, unsigned n) { char m; m = (char)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void f24(int *p, unsigned n) { char m; m = n; m &= 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
