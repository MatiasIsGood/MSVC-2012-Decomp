// Marks the block that tests for zero trips before a loop: a two-way branch whose taken side enters the loop's end part directly.
struct tagLOOP;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    char field_10[0x14];
    int number;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0x9c];
    tagLOOP *loop;
    char field_b0[8];
    int number;
};
struct tagLOOP {
    char field_0[0x18];
    tagBLOCK *last;
};
struct ThreadState {
    char field_0[0xdc78];
    char *arcs;
    char *blocks;
};
extern __declspec(thread) ThreadState tls_0;
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);
// @ 0x101c2af0 exact
void WGIdentifyZeroTripTest(tagARC *arc, tagLOOP *loop)
{
    tagBLOCK *block = arc->source;
    if (block->outgoing && !block->outgoing->nextOut) {
        tagARC *in = block->incoming;
        if (!in || in->nextIn)
            return;
        block = in->source;
    }
    tagARC *second = block->outgoing->nextOut;
    if (!second || second->nextOut)
        return;
    tagARC *taken, *notTaken;
    FgTakenNotTaken(block, &taken, &notTaken);
    tagBLOCK *entered = taken->destination;
    if (loop != entered->loop)
        return;
    if (loop && entered->number < loop->last->number)
        return;
    if (tls_0.arcs[taken->number])
        return;
    tls_0.blocks[block->number] = 1;
}
