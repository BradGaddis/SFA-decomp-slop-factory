typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Node Node;
struct Node {
    u8 pad_00[4];
    u16 f_00_7 : 7;
    u16 f_06_3 : 3;
    u16 f_09_7 : 6;
    u8 pad_06[6];
    u8 f_0C;
    u8 pad_0D[0x3F];
    Node *f_4C;
};

extern Node __files;
extern void __begin_critical_region(s32);
extern void __end_critical_region(s32);
extern void fn_801F6630(Node *);
extern void free(void *);

void __close_all(void) {
    Node *p;
    Node *t;

    p = &__files;
    __begin_critical_region(2);
    while (p != 0) {
        if (p->f_06_3 != 0) {
            fn_801F6630(p);
        }
        t = p;
        p = p->f_4C;
        if (t->f_0C != 0) {
            free(t);
        } else {
            t->f_06_3 = 3;
            if (p != 0 && p->f_0C != 0) {
                t->f_4C = 0;
            }
        }
    }
    __end_critical_region(2);
}
