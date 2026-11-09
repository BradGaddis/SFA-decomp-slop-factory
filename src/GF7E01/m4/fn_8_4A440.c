#include "types.h"

typedef struct Entry Entry;
struct Entry { u32 f_0; Entry *next; u32 key; };
typedef struct List { u32 f_0; Entry sentinel; } List;
extern void fn_8_8C24(Entry **out, List *list, Entry **first, Entry **last);

void fn_8_4A440(List *list, u32 **pp) {
    Entry *end = &list->sentinel;
    Entry *it;

    for (it = end->next; it != end; it = it->next) {
        u32 key = **pp;
        if (it->key == key) {
            Entry *p = it->next;
            Entry *out;
            Entry *first;
            Entry *last;

            while (p != end) {
                if (p->key != key) {
                    break;
                }
                p = p->next;
            }
            last = p;
            first = it;

            fn_8_8C24(&out, list, &first, &last);
            it = out;
            if (it == end) {
                break;
            }
        }
    }
}
