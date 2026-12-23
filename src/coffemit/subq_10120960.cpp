// @ 0x10120960 open 84%
// coffemit.obj: BTree<10, tagCOFF_SYM>::Add - store item at index, growing the tree as needed.
// The 2005 compiler has the same function (BtreeAdd in misc.c), used as the guide; the field
// names are the ones of BTree in coffemit.h (root, count, field_8 = shift, height, leafSize,
// nodeSize, leafBits, nodeBits, limit).
#include "coffemit.h"
#include "pool.h"

struct tagCOFF_SYM;

template<int Pool, class T>
void BTree<Pool, T>::Add(unsigned index, T *item)
{
    unsigned *node;
    unsigned h, span, idx;
    int shift;

    if (index >= count)
        count = index + 1;
    h = height;
    shift = field_8;
    node = (unsigned *)root;
    span = h > 1 ? leafSize : nodeSize;
    for (;;) {
        idx = (index - node[0]) >> shift;
        if (idx >= span) {
            // the root is full: add a level above it
            unsigned *nn = (unsigned *)getmem(Pool, nodeSize * 4 + 4);
            nn[0] = node[0];
            nn[1] = (unsigned)node;
            field_8 += h < 2 ? leafBits : nodeBits;
            height++;
            shift = field_8;
            h = height;
            root = nn;
            span = nodeSize;
            node = nn;
            continue;
        }
        if (h < 2)
            break;
        unsigned *child = (unsigned *)node[idx + 1];
        if (child == 0) {
            child = (unsigned *)getmem(Pool, (h > 2 ? nodeSize : leafSize) * 4 + 4);
            child[0] = (idx << shift) + node[0];
            node[idx + 1] = (unsigned)child;
        }
        h--;
        node = child;
        if (h > 1) {
            span = nodeSize;
            shift -= nodeBits;
        } else {
            span = leafSize;
            shift -= leafBits;
        }
    }
    node[idx + 1] = (unsigned)item;
    ++limit;
}

template void BTree<10, tagCOFF_SYM>::Add(unsigned, tagCOFF_SYM *);
