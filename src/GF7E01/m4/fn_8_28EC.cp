#include "types.h"

struct T { u32 a, b, c; };

extern "C" T lbl_8_data_9BC;
extern "C" void fn_8_33A4(void*, void*, void*, T*, void**);

extern "C" void fn_8_28EC(void* a, void* b, void* c, void* d) {
    T tmp = lbl_8_data_9BC;
    void* v = c;
    fn_8_33A4(a, b, d, &tmp, &v);
}
