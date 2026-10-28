#include "types.h"

typedef struct Node Node;
struct Node {
    /* 0x0 */ Node* next;
    /* 0x4 */ Node* prev;
};

extern Node* lbl_802DE940[];
extern Node* lbl_802DE9C0[];

void fn_80146130(Node* node) {
    Node** head = &lbl_802DE940[*(u32*) ((u8*) node + 0xC)];
    Node** tail = &lbl_802DE9C0[*(u32*) ((u8*) node + 0xC)];

    if (*head == *tail) {
        *tail = 0;
        *head = 0;
        return;
    }
    if (node == *head) {
        *head = node->next;
        (*head)->prev = 0;
        return;
    }
    if (node == *tail) {
        *tail = node->prev;
        (*tail)->next = 0;
        return;
    }
    {
        Node* prev = node->prev;
        Node* next = node->next;

        prev->next = next;
        next->prev = prev;
    }
}
