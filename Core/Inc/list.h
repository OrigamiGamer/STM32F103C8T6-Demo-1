#ifndef LIST_H
#define LIST_H

#include <stdint.h>

#define DEFINE_NODE_TYPE(DataType, TypeName)                                   \
    struct TypeName;                                                           \
    struct TypeName {                                                          \
        struct TypeName *prev;                                                 \
        struct TypeName *next;                                                 \
        DataType data;                                                         \
    }

DEFINE_NODE_TYPE(uint8_t, node_uint8_t);
DEFINE_NODE_TYPE(uint16_t, node_uint16_t);

#define NODE_LINK(left, right)                                                 \
    do {                                                                       \
        left.next = &right;                                                    \
        right.prev = &left;                                                    \
    } while (0)

// void _test() {
//     struct node_uint8_t node1;
//     struct node_uint8_t node2;
//     node1.data = 0xFFU;
//     NODE_LINK(node1, node2);
// }

#endif // LIST_H