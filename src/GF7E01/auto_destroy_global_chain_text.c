#include "types.h"

typedef struct DestructorChain {
    struct DestructorChain *next;
    void *destructor;
    void *object;
} DestructorChain;

extern DestructorChain *__global_destructor_chain;

void __destroy_global_chain(void)
{
    DestructorChain *chain;

    while ((chain = __global_destructor_chain) != NULL) {
        __global_destructor_chain = chain->next;
        ((void (*)(void *, int)) chain->destructor)(chain->object, -1);
    }
}

__declspec(section ".dtors") static void (*const _dtors[])(void) = {
    __destroy_global_chain
};
