#include "types.h"

struct Node {
    Node *prev;  // 0x0  left
    Node *next;  // 0x4  right
    Node *up;    // 0x8  parent | colour
};

extern "C" void fn_8_4DF2C(Node *, Node **);
extern "C" void fn_8_4DFAC(Node *, Node **);

extern "C" void fn_8_4C4E4(Node *arg0, Node *arg1) {
    Node *sp8;
    Node *temp_r0;
    Node *temp_r3_6;
    Node *temp_r5_2;
    Node *temp_r5_5;
    Node *temp_r6_3;
    Node *temp_r6_4;
    Node *temp_r7_2;
    Node *temp_r7_3;
    Node *temp_r5;
    Node *temp_r6;
    Node *temp_r6_2;
    Node *temp_r7;
    Node *var_r4;
    Node *var_r5;
    Node *var_r5_2;
    s32 temp_cr0_eq;
    Node *temp_r0_2;
    Node *temp_r0_3;
    s32 temp_r3;
    Node *temp_r3_3;
    s32 temp_r3_5;
    Node *temp_r3_7;
    u8 var_r30;
    u8 var_r0;
    Node *temp_r3_2;
    Node *temp_r3_4;
    Node *temp_r4;
    Node *temp_r5_3;
    Node *temp_r5_4;
    Node *var_r31;

    sp8 = arg1;
    var_r4 = arg0;
    if (arg0->prev == NULL) {
        goto block_11;
    }
    var_r5 = arg0->next;
    if (var_r5 == NULL) {
        goto block_11;
    }
    if (var_r5 == NULL) {
        goto loop_9;
    }
    goto loop_5;
block_4:
    var_r5 = temp_r0;
loop_5:
    temp_r0 = var_r5->prev;
    if (temp_r0 != NULL) {
        goto block_4;
    }
    var_r4 = var_r5;
    goto block_11;
block_8:
    var_r4 = temp_r5;
loop_9:
    temp_r5 = (Node *) ((u32) var_r4->up & ~1u);
    if (var_r4 != temp_r5->prev) {
        goto block_8;
    }
    var_r4 = temp_r5;
block_11:
    var_r5_2 = var_r4->prev;
    if (var_r5_2 == NULL) {
        goto block_13;
    }
    goto block_14;
block_13:
    var_r5_2 = var_r4->next;
block_14:
    temp_r6 = (Node *) ((u32) var_r4->up & ~1u);
    var_r31 = temp_r6;
    if (!var_r5_2) {
        goto block_16;
    }
    var_r5_2->up = (Node *) ((u32) temp_r6 | ((u32) var_r5_2->up & 1));
block_16:
    temp_r6_2 = (Node *) ((u32) var_r4->up & ~1u);
    if (var_r4 != temp_r6_2->prev) {
        goto block_18;
    }
    temp_r6_2->prev = var_r5_2;
    var_r30 = 1;
    goto block_19;
block_18:
    temp_r6_2->next = var_r5_2;
    var_r30 = 0;
block_19:
    var_r0 = !((u32) var_r4->up & 1);
    if (var_r4 == arg0) {
        goto block_34;
    }
    var_r4->up = (Node *) (((u32) var_r4->up & 1u) | ((u32) arg0->up & ~1u));
    temp_r7 = (Node *) ((u32) var_r4->up & ~1u);
    if (arg0 != temp_r7->prev) {
        goto block_22;
    }
    temp_r7->prev = var_r4;
    goto block_23;
block_22:
    temp_r7->next = var_r4;
block_23:
    var_r4->prev = arg0->prev;
    temp_r7_2 = var_r4->prev;
    if (temp_r7_2 == NULL) {
        goto block_25;
    }
    temp_r7_2->up = (Node *) ((u32) var_r4 | ((u32) temp_r7_2->up & 1));
    goto block_26;
block_25:
    var_r31 = var_r4;
block_26:
    var_r4->next = arg0->next;
    temp_r7_3 = var_r4->next;
    if (temp_r7_3 == NULL) {
        goto block_28;
    }
    temp_r7_3->up = (Node *) ((u32) var_r4 | ((u32) temp_r7_3->up & 1));
    goto block_29;
block_28:
    var_r31 = var_r4;
block_29:
    if (!((u32) arg0->up & 1)) {
        goto block_31;
    }
    var_r4->up = (Node *) ((u32) var_r4->up | 1);
    goto block_32;
block_31:
    var_r4->up = (Node *) ((u32) var_r4->up & ~1u);
block_32:
    if (sp8 != arg0) {
        goto block_37;
    }
    sp8 = var_r4;
    goto block_37;
block_34:
    if (var_r5_2 != NULL) {
        goto block_37;
    }
    if (arg0 != sp8) {
        goto block_37;
    }
    var_r0 = 0;
block_37:
    if (!var_r0) {
        goto block_73;
    }
    goto loop_68;
block_39:
    if (var_r30 == 0) {
        goto block_54;
    }
    temp_r6_3 = var_r31->next;
    temp_r3 = (s32) temp_r6_3->up;
    if ((temp_r3 & 1) != 0) {
        goto block_42;
    }
    temp_r6_3->up = (Node *) (temp_r3 & ~1u);
    var_r31->up = (Node *) ((u32) var_r31->up | 1);
    fn_8_4DF2C(var_r31, &sp8);
block_42:
    temp_r6_3 = var_r31->next;
    temp_r5_2 = temp_r6_3->prev;
    if (temp_r5_2 == NULL) {
        goto block_44;
    }
    if ((u32) temp_r5_2->up & 1) {
        goto block_47;
    }
block_44:
    temp_r3_2 = temp_r6_3->next;
    if (!temp_r3_2) {
        goto block_46;
    }
    if ((u32) temp_r3_2->up & 1) {
        goto block_47;
    }
block_46:
    var_r5_2 = var_r31;
    temp_r6_3->up = (Node *) ((u32) temp_r6_3->up | 1);
    temp_r3_3 = (Node *) ((u32) var_r31->up & ~1u);
    temp_r0_2 = temp_r3_3->prev;
    var_r31 = temp_r3_3;
    var_r30 = (u32) var_r5_2 == (u32) temp_r0_2;
    goto loop_68;
block_47:
    temp_r3_4 = temp_r6_3->next;
    if (temp_r3_4 == NULL) {
        goto block_49;
    }
    if ((u32) temp_r3_4->up & 1) {
        goto block_50;
    }
block_49:
    temp_r5_2->up = (Node *) ((u32) temp_r5_2->up & ~1u);
    temp_r6_3->up = (Node *) ((u32) temp_r6_3->up | 1);
    fn_8_4DFAC(var_r31->next, &sp8);
block_50:
    if (!((u32) var_r31->up & 1)) {
        goto block_52;
    }
    temp_r6_3->up = (Node *) ((u32) temp_r6_3->up | 1);
    goto block_53;
block_52:
    temp_r6_3->up = (Node *) ((u32) temp_r6_3->up & ~1u);
block_53:
    var_r31->up = (Node *) ((u32) var_r31->up & ~1u);
    temp_r5_3 = temp_r6_3->next;
    temp_r5_3->up = (Node *) ((u32) temp_r5_3->up & ~1u);
    fn_8_4DF2C(var_r31, &sp8);
    var_r5_2 = sp8;
    goto loop_68;
block_54:
    temp_r6_4 = var_r31->prev;
    temp_r3_5 = (s32) temp_r6_4->up;
    if ((temp_r3_5 & 1) != 0) {
        goto block_56;
    }
    temp_r6_4->up = (Node *) (temp_r3_5 & ~1u);
    var_r31->up = (Node *) ((u32) var_r31->up | 1);
    fn_8_4DFAC(var_r31, &sp8);
block_56:
    temp_r3_6 = temp_r6_4->prev;
    if ((temp_r3_6 == 0)) {
        goto block_58;
    }
    if ((u32) temp_r3_6->up & 1) {
        goto block_61;
    }
block_58:
    temp_r4 = temp_r6_4->next;
    if (temp_r4 == NULL) {
        goto block_60;
    }
    if ((u32) temp_r4->up & 1) {
        goto block_61;
    }
block_60:
    var_r5_2 = var_r31;
    temp_r6_4->up = (Node *) ((u32) temp_r6_4->up | 1);
    temp_r3_7 = (Node *) ((u32) var_r31->up & ~1u);
    temp_r0_3 = temp_r3_7->prev;
    var_r31 = temp_r3_7;
    var_r30 = (u32) var_r5_2 == (u32) temp_r0_3;
    goto loop_68;
block_61:
    if (temp_r3_6 == NULL) {
        goto block_63;
    }
    if ((u32) temp_r3_6->up & 1) {
        goto block_64;
    }
block_63:
    temp_r5_4 = temp_r6_4->next;
    temp_r5_4->up = (Node *) ((u32) temp_r5_4->up & ~1u);
    temp_r6_4->up = (Node *) ((u32) temp_r6_4->up | 1);
    fn_8_4DF2C(temp_r6_4, &sp8);
block_64:
    if (!((u32) var_r31->up & 1)) {
        goto block_66;
    }
    temp_r6_4->up = (Node *) ((u32) temp_r6_4->up | 1);
    goto block_67;
block_66:
    temp_r6_4->up = (Node *) ((u32) temp_r6_4->up & ~1u);
block_67:
    var_r31->up = (Node *) ((u32) var_r31->up & ~1u);
    temp_r5_5 = temp_r6_4->prev;
    temp_r5_5->up = (Node *) ((u32) temp_r5_5->up & ~1u);
    fn_8_4DFAC(var_r31, &sp8);
    var_r5_2 = sp8;
loop_68:
    if (var_r5_2 == sp8) {
        goto block_71;
    }
    if (var_r5_2 == NULL) {
        goto block_39;
    }
    if (!((u32) var_r5_2->up & 1)) {
        goto block_39;
    }
block_71:
    if (var_r5_2 == NULL) {
        goto block_73;
    }
    var_r5_2->up = (Node *) ((u32) var_r5_2->up & ~1u);
block_73:
    return;
}
