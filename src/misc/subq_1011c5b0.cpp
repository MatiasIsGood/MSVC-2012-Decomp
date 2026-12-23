// @ 0x1011c5b0 open 79% frame: the original 8-aligns esp (frame align on); profile-driven register allocation (compare edx, left edi, right esi, tail ebx) cannot be forced on 17.00-x86.
// MscMergeSort<tagSYMLIST>: bottom-up merge sort of a tagSYMLIST list. merge is inlined in the
// original, and inside it the comparator call is speculatively devirtualised for
// CompareSymListOrder (its body calls CompareSymOrderInternal; the indirect call is cold).
// Neighbours: src/unwindmd/merge_sort.cpp, src/unwindmd/wrap_lists.cpp, src/factor/canonsort.cpp.
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
class SymbolEmission {
public:
    static int CompareSymListOrder(tagSYMLIST *, tagSYMLIST *);
    static int CompareSymOrderInternal(tagSYMBOL *, tagSYMBOL *);
};

template<class T>
__forceinline T *merge(T *left, T *right, int (*compare)(T *, T *), T **last)
{
    T head;
    T *tail = &head;
    while (left) {
        if (!right)
            break;
        int c;
        if (compare == SymbolEmission::CompareSymListOrder)
            c = SymbolEmission::CompareSymOrderInternal(left->sym, right->sym);
        else
            c = compare(left, right);
        if (c <= 0) {
            tail->next = left;
            tail = left;
            left = left->next;
        } else {
            tail->next = right;
            tail = right;
            right = right->next;
        }
    }
    if (right)
        tail->next = right;
    else
        tail->next = left;
    while (tail->next)
        tail = tail->next;
    *last = tail;
    return head.next;
}

template<class T>
T *MscMergeSort(T *list, int (*compare)(T *, T *), T **last)
{
    T head;
    T *left = 0, *right = 0, *tail = 0;
    head.next = list;
    for (int k = 1; left != head.next && right != head.next; k *= 2) {
        T *prev = &head;
        T *p = head.next;
        while (p) {
            T *q = left = p;
            for (int i = 1; q->next && i < k; i++)
                q = q->next;
            right = q->next;
            if (!right) {
                prev->next = left;
                tail = q;
                break;
            }
            q->next = 0;
            q = right;
            for (int i = 1; q->next && i < k; i++)
                q = q->next;
            p = q->next;
            q->next = 0;
            T *merged = merge(left, right, compare, &tail);
            T *last = tail;
            prev->next = merged;
            prev = last;
        }
    }
    if (last)
        *last = tail;
    return head.next;
}

template tagSYMLIST *MscMergeSort(tagSYMLIST *, int (*)(tagSYMLIST *, tagSYMLIST *), tagSYMLIST **);
