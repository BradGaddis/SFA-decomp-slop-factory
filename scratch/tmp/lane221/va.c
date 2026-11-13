extern void va1();
extern void va2(unsigned, ...);
extern void va3(unsigned, unsigned, unsigned, float);
extern void fn4(unsigned, unsigned, unsigned, float, ...);
extern float fr(unsigned);
void a1(unsigned x, unsigned y, unsigned z) { float f; f = fr(x); va1((unsigned)&x, y, z, f); }
void a2(unsigned x, unsigned y, unsigned z) { float f; f = fr(x); va2((unsigned)&x, y, z, f); }
void a3(unsigned x, unsigned y, unsigned z) { float f; f = fr(x); va3((unsigned)&x, y, z, f); }
void a4(unsigned x, unsigned y, unsigned z) { float f; f = fr(x); fn4((unsigned)&x, y, z, f); }
void a5(unsigned x, unsigned y, unsigned z) { float f; f = fr(x); va2((unsigned)&x, y, z); }
