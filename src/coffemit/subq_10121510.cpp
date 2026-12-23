// @ 0x10121510 open 40% partial: the descent and leaf insert are read off the listing; the node
// split/re-root path is not reconstructed (no 2005 source for BTree in the vault).
struct tagCOFF_PHYSSECT;
char *getmem(unsigned, unsigned);

template <int Pool, class T> class BTree {
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    Node *root;         // +0
    unsigned count;     // +4
    unsigned shift;     // +8
    unsigned height;    // +0xc
    unsigned innerSize, leafSize;   // +0x10, +0x14
    unsigned innerBits, leafBits;   // +0x18, +0x1c
public:
    unsigned used;      // +0x20
private:
    void Add(unsigned index, T *item);
};

template <int Pool, class T>
void BTree<Pool, T>::Add(unsigned index, T *item)
{
    if (index >= count)
        count = index + 1;
    Node *node = root;
    unsigned sh = shift;
    unsigned h = height;
    while (h > 1) {
        unsigned i = (index - node->base) >> sh;
        Node *child = node->children[i + 1];
        if (child == 0) {
            child = (Node *)getmem(0xa, innerSize * 4 + 4);
            node->children[i + 1] = child;
        }
        node = child;
        sh -= innerBits;
        --h;
    }
    node->items[index - node->base + 1] = item;
    ++used;
}

template void BTree<10, tagCOFF_PHYSSECT>::Add(unsigned, tagCOFF_PHYSSECT *);
