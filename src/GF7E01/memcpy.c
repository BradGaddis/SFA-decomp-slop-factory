#include <string.h>

__declspec(section ".init") void* memcpy(void* dest, const void* src, size_t num) {
    const char* p;
    char* q;

    if ((const char*)src >= (const char*)dest) {
        p = (const char*)src - 1;
        q = (char*)dest - 1;
        num++;
        while (--num) {
            *++q = *++p;
        }
    } else {
        p = (const char*)src + num;
        q = (char*)dest + num;
        num++;
        while (--num) {
            *--q = *--p;
        }
    }
    return dest;
}
