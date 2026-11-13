
extern "C" {
extern void g(int);
void f(int x) { if (x) { g(x); } }
}
