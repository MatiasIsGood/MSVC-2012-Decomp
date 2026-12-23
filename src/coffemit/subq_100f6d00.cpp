// @ 0x100f6d00 open 92%
// coffemit.obj: BTree<10, tagSTRINGTABLEITEM>::Foreach - the next item of the walk under way
// in index order, or the start of a walk when `restart`. The stack and the free list are the
// BNodeStack lists of the tree; the layout is the one of BTree in src/coffemit/walk_dbb0.cpp.
struct tagSTRINGTABLEITEM;
struct tagSYMKEYLIST;
struct tagTUPLIST;

template <class T> T *MscListNew(int pool, T **freeList);
template <class T> void MscListUnlink(T *item, T **head);
template <class T> void MscListFreeList(T *list, T **freeList);

template <int Pool, class T> class BTree {
public:
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    Node *root;                                 // 0x00
    unsigned count;                             // 0x04
    unsigned field_8;                           // 0x08
    unsigned height;                            // 0x0c
    unsigned leafSize;                          // 0x10
    unsigned nodeSize;                          // 0x14
    unsigned leafBits;                          // 0x18
    unsigned nodeBits;                          // 0x1c
    unsigned limit;                             // 0x20
    struct BNodeStack {
        BNodeStack *next;                       // 0x00
        Node *node;                             // 0x04
        unsigned index;                         // 0x08
    };
    BNodeStack *stack;                          // 0x24
    BNodeStack *freeList;                       // 0x28
    unsigned level;                             // 0x2c
    T *Foreach(bool restart);
};

template <int Pool, class T>
T *BTree<Pool, T>::Foreach(bool restart)
{
    if (restart) {
        MscListFreeList((tagSYMKEYLIST *)stack, (tagSYMKEYLIST **)&freeList);
        stack = 0;
    }
    if (stack == 0) {
        BNodeStack *entry = MscListNew(Pool, &freeList);
        entry->node = (Node *)root;
        entry->index = 0;
        stack = entry;
        level = height;
        return 0;
    }
    unsigned depth = level;
    for (;;) {
        BNodeStack *top = stack;
        Node *node = top->node;
        unsigned at = top->index;
        unsigned size = depth > 1 ? leafSize : nodeSize;
        if (depth > 1) {
            for (; at < size; at++) {
                Node *child = node->children[at];
                if (child) {
                    BNodeStack *entry = MscListNew(Pool, &freeList);
                    entry->node = child;
                    entry->next = stack;
                    stack = entry;
                    depth--;
                    break;
                }
            }
        } else {
            for (; at < size; at++) {
                T *item = node->items[at];
                if (item) {
                    level = 1;
                    top->index = at + 1;
                    return item;
                }
            }
        }
        if (at == size) {
            BNodeStack *entry = stack;
            MscListUnlink((tagTUPLIST *)entry, (tagTUPLIST **)&stack);
            entry->next = freeList;
            freeList = entry;
            if (!stack) {
                level = 0;
                return 0;
            }
            depth++;
            stack->index++;
        }
    }
}

template tagSTRINGTABLEITEM *BTree<10, tagSTRINGTABLEITEM>::Foreach(bool);
