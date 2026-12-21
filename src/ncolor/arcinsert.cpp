// Choose the block in which to insert a load for an existing control-flow arc.
class Tuple;
struct tagFUNC;
struct tagSYM;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *target;
};

struct tagBLOCK {
    char pad_0[8];
    tagARC *pred;
    tagARC *succ;
    char pad_10[0xa8];
    int number;
};

struct tagNCOLLOAD {
    char pad_0[0xc];
    unsigned from;
    unsigned to;
};

extern __declspec(thread) tagBLOCK **tls_f64c;
Tuple *NColGetBlockLoadPosition(tagBLOCK *);
unsigned char NColMdRequiresSingleSuccAirlock(tagSYM *, tagBLOCK *);
tagBLOCK *FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
Tuple *NColGetBlockLoadPositionStart(tagBLOCK *);

// @ 0x1019db00 open 90% regalloc: the original reads both block indices before the TLS table. The source returns null for a missing outgoing arc instead of using an unset candidate.
Tuple *__fastcall NColGetArcInsertPoint(tagNCOLLOAD *load, tagFUNC *func, tagBLOCK **out, tagSYM *sym)
{
    tagBLOCK *from = tls_f64c[load->from];
    tagBLOCK *to = tls_f64c[load->to];
    tagARC *arc = from->succ;
    if (arc && !arc->nextOut && !NColMdRequiresSingleSuccAirlock(sym, from)) {
        *out = from;
        return NColGetBlockLoadPosition(from);
    }
    if (to->pred && !to->pred->nextIn) {
        *out = to;
        return NColGetBlockLoadPositionStart(to);
    }

    // A valid request names an existing arc out of the source block.
    if (!arc)
        return 0;
    tagBLOCK *candidate;
    for (; arc; arc = arc->nextOut) {
        candidate = arc->target;
        if (candidate == to)
            break;
        if (candidate->number < 0 && candidate->succ->target == to)
            break;
    }
    if (candidate == to)
        candidate = FgInsertAirlockBlock(func, arc, from, to);
    *out = candidate;
    return NColGetBlockLoadPosition(candidate);
}
