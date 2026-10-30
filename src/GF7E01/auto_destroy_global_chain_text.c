#include "types.h"

typedef struct DestructorChain {
    struct DestructorChain* next;
    void (*dtor)(void*, int);
    void* obj;
} DestructorChain;

extern DestructorChain* __global_destructor_chain;

void __destroy_global_chain(void);

__declspec(section ".dtors") static void (*const dtors[])(void) = { __destroy_global_chain };

void __destroy_global_chain(void) {
    while (__global_destructor_chain != NULL) {
        DestructorChain* chain = __global_destructor_chain;

        __global_destructor_chain = chain->next;
        chain->dtor(chain->obj, -1);
    }
}
