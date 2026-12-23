// @ 0x10121510 open 80%
// B-tree insert: descend to the slot, creating nodes as needed, and add a
// level when the slot lies past the node's range.

struct tagCOFF_PHYSSECT;
enum tagMEMPOOL { CoffPool = 10 };
char *__fastcall getmem(tagMEMPOOL, unsigned);

template <int Pool, class T> class BTree {
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    Node *root;                     // +0
    unsigned count;                 // +4
    int shift;                      // +8
    unsigned height;                // +0xc
    unsigned innerSize;             // +0x10
    unsigned leafSize;              // +0x14
    unsigned innerBits;             // +0x18
    unsigned leafBits;              // +0x1c
    unsigned used;                  // +0x20
    void Add(unsigned index, T *item);
};

template <int Pool, class T>
void BTree<Pool, T>::Add(unsigned index, T *item)
{
    if (index >= count)
        count = index + 1;
    unsigned h = height;
    int sh = shift;
    Node *node = root;
    for (;;) {
        unsigned size = h > 1 ? innerSize : leafSize;
        unsigned slot = (index - node->base) >> sh;
        if (slot >= size) {
            Node *newRoot = (Node *)getmem(CoffPool, innerSize * 4 + 4);
            newRoot->base = node->base;
            newRoot->children[0] = node;
            shift += h > 1 ? innerBits : leafBits;
            h = ++height;
            root = newRoot;
            node = newRoot;
            continue;
        }
        if (h <= 1) {
            node->items[slot] = item;
            ++used;
            return;
        }
        Node **link = &node->children[slot];
        if (!*link) {
            Node *child = (Node *)getmem(CoffPool, (h > 2 ? innerSize : leafSize) * 4 + 4);
            child->base = (index << sh) + node->base;
            *link = child;
            node = child;
        } else {
            node = *link;
        }
        --h;
        sh -= h > 1 ? innerBits : leafBits;
    }
}

template void BTree<10, tagCOFF_PHYSSECT>::Add(unsigned, tagCOFF_PHYSSECT *);
