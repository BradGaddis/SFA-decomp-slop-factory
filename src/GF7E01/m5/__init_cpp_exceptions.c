typedef struct Chain {
    struct Chain *next;
    void (*fn)(void *, int);
    void *arg;
} Chain;

extern Chain *__global_destructor_chain;

void __destroy_global_chain(void)
{
    Chain *p;
    while ((p = __global_destructor_chain) != 0) {
        __global_destructor_chain = p->next;
        p->fn(p->arg, -1);
    }
}

__declspec(section ".dtors") void (*__destroy_global_chain_reference)(void) = __destroy_global_chain;
