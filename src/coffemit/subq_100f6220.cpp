// @ 0x100f6220 open 94%
// BTree<10, tagCOFF_PHYSSECT>::Foreach(bool): the next item of the walk in index order,
// or the first one when restart is set. From coffemit.obj.
struct tagCOFF_PHYSSECT;
template <class T> T *MscListNew(int pool, T **freeList);
template <class T> void MscListUnlink(T *item, T **head);
template <class T> void MscListFreeList(T *list, T **freeList);
struct tagTUPLIST;
struct tagSYMKEYLIST;

template <int Pool, class T> class BTree {
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    Node *root;
    unsigned count;
    unsigned shift;
    unsigned height;
    unsigned innerSize, leafSize;
    unsigned innerBits, leafBits;
public:
    unsigned used;
    struct BNodeStack {
        BNodeStack *next;
        Node *node;
        unsigned index;
    };
private:
    BNodeStack *stack;
    BNodeStack *freeList;
    unsigned level;
public:
    T *Foreach(bool restart);
};

template <class T>
static __forceinline void Push(T *item, T **list)
{
    item->next = *list;
    *list = item;
}

template <int Pool, class T>
T *BTree<Pool, T>::Foreach(bool restart)
{
    if (restart && stack) {
        MscListFreeList((tagSYMKEYLIST *)stack, (tagSYMKEYLIST **)&freeList);
        stack = 0;
        level = 0;
    }
    if (restart) {
        BNodeStack *entry = MscListNew(Pool, &freeList);
        entry->next = 0;
        entry->node = root;
        stack = entry;
        level = height;
    }
    unsigned depth = level;
    for (;;) {
        BNodeStack *top = stack;
        Node *node = top->node;
        unsigned at = top->index;
        unsigned size = depth > 1 ? innerSize : leafSize;
        if (depth > 1) {
            for (; at < size; at++) {
                Node *child = node->children[at];
                if (child) {
                    BNodeStack *entry = MscListNew(Pool, &freeList);
                    entry->node = child;
                    Push(entry, &stack);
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
            Push(entry, &freeList);
            if (!stack) {
                level = 0;
                return 0;
            }
            depth++;
            stack->index++;
        }
    }
}

template tagCOFF_PHYSSECT *BTree<10, tagCOFF_PHYSSECT>::Foreach(bool);
