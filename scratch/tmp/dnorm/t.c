typedef float f32;
typedef int s32;
__declspec(section ".data") static f32 seed(s32 n) {
    f32 v = (f32) n;
    v = v * 1.85114329734237e-40f;
    v = v * 1.000669068290613e-34f;
    v = v * 1.5518369315425492e-36f;
    return v;
}
int foo(int x){ return x+1; }
