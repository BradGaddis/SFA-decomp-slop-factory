int f1(unsigned m){ switch (m) { case 0: case 1: case 3: return 1; default: return 2; } }
int f2(unsigned m){ switch (m) { case 1: case 0: case 3: return 1; default: return 2; } }
int f3(unsigned m){ switch (m) { case 3: case 0: case 1: return 1; default: return 2; } }
int f4(unsigned m){ switch (m) { case 0: case 1: case 3: return 1; case 2: return 2; } }
int f5(unsigned m){ switch (m) { case 0: case 1: return 1; case 3: return 1; default: return 2; } }
int f6(unsigned m){ switch (m) { case 0: case 1: return 1; case 2: return 2; case 3: return 1; } }
int f7(unsigned m){ if (m == 2) return 2; return 1; }
int f8(unsigned m){ switch (m & 3) { case 0: case 1: case 3: return 1; default: return 2; } }
int f9(unsigned m){ switch (m) { case 0: return 1; case 1: return 1; case 2: return 2; case 3: return 1; } }
int f10(signed char m){ switch (m) { case 0: case 1: case 3: return 1; default: return 2; } }
int f11(unsigned short m){ switch (m) { case 0: case 1: case 3: return 1; default: return 2; } }
