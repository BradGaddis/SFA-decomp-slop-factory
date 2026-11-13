typedef unsigned char u8;
typedef float f32;
extern const f32 c;
void f(f32 *p){ *p = c; }
extern const f32 c2;
void g(f32 *p){ f32 t = c2; *p = t; p[1] = c2; }
