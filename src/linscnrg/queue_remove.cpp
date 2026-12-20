#include "linscnrg.h"
tagLSRAINTERVAL *LsraPriQGetTop(tagLSRAPRIQ *);

// @ 0x1009d420 forced 0,1,2,3,5,6,7,8,4
void LsraPriQDownHeap(tagLSRAPRIQ *q, int i)
{
    while (i + 1 <= q->count / 2) {
        int child = 2 * i + 1;
        if (child + 1 < q->count && q->compare(q->arr, child + 1, child) < 0)
            ++child;
        if (q->compare(q->arr, i, child) < 0)
            break;
        tagLSRAINTERVAL *item = q->arr[i];
        q->arr[i] = q->arr[child];
        q->arr[child] = item;
        i = child;
    }
}

// @ 0x101968e0 forced 0,1,2,3,4,6,8,10,12,16,17,18,19,9,11,13,14,15,5,7
tagLSRAINTERVAL *LsraPriQDeleteItem(tagLSRAPRIQ *q, unsigned long index)
{
    int i;
    tagLSRAINTERVAL *item;
    for (i = 0; i < q->count; ++i) {
        item = q->arr[i];
        if ((unsigned long)item->field_14 == index)
            break;
    }
    if (i == q->count)
        return 0;
    if (!i)
        return LsraPriQGetTop(q);
    if (i == q->count - 1) {
        --q->count;
        return item;
    }
    int leaf = i;
    while (2 * leaf + 1 < q->count)
        leaf = 2 * leaf + 1;
    if (i != leaf) {
        q->arr[i] = q->arr[leaf];
        q->arr[leaf] = 0;
        LsraPriQDownHeap(q, i);
    }
    if (leaf != --q->count) {
        q->arr[leaf] = q->arr[q->count];
        LsraPriQUpHeap(q, leaf);
    }
    return item;
}
