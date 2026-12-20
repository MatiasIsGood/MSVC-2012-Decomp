// Inserts an interval into the linear-scan register allocator priority queue.
struct tagLSRAINTERVAL;

struct tagLSRAPRIQ {
    tagLSRAINTERVAL **items; // 0x00
    int count;               // 0x04
    int capacity;            // 0x08
};

void __fastcall LsraPriQResize(tagLSRAPRIQ *q);
void __fastcall LsraPriQUpHeap(tagLSRAPRIQ *q, int idx);

// @ 0x10196a30 forced 0,2/1; frame align pad
void __fastcall LsraPriQAdd(tagLSRAPRIQ *q, tagLSRAINTERVAL *item)
{
    if (q->capacity == q->count)
        LsraPriQResize(q);
    q->items[q->count] = item;
    LsraPriQUpHeap(q, q->count++);
}
