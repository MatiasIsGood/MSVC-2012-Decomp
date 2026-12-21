// build: ltcg
// Can the previous assignment extend to this tuple?
#include "fleet/tuple_s003.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagSYM {
    unsigned short type;
    char pad_2[0xa];
    tagSYM *home;
    char pad_10[0x14];
    int size;
    int offset;
};
struct tagNCOLREGION {
    char pad[0x10];
    tagNCOLTUPRGN *ranges;
    char pad_14[8];
    tagSYM *reg;
};
struct tagBLOCK {
    char pad[0xac];
    void *loop;
};
struct ExtraAvail {
    ExtraAvail *next;
    void *instr;
    tagSYM *reg;
};
struct tagNCOLLIFETIME;
struct AllocatorState {
    char pad_0[0xf64c];
    tagBLOCK **blocks;
    unsigned *blockOf;
    char pad_f654[0x88];
    ExtraAvail *extra;
};
__declspec(thread) AllocatorState tls_0;

tagNCOLREGION *NColRegionPrior(tagNCOLLIFETIME *, unsigned, unsigned *);
int NColExternalFlowEntersRange(unsigned, unsigned, tagNCOLTUPRGN *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColPhysregUseInRange(tagNCOLLIFETIME *, tagSYM *, unsigned, unsigned);

// @ 0x100c8a70 open 90% regalloc: the original saves esi after the type test and keeps start in it across three calls. This build saves esi up front, reloads start and uses esi for the register overlap checks.
int NColCanExtendAlreadyProcessed(unsigned pos, tagNCOLLIFETIME *life, Tuple *tuple, tagNCOLLIFETIME *other)
{
    unsigned start;
    tagNCOLREGION *prior = NColRegionPrior(life, pos, &start);
    if (!prior)
        return 0;
    tagSYM *reg = prior->reg;
    if (!reg || (((unsigned short)tuple->type.bits ^ reg->type) & 0xfff))
        return 0;
    if (tls_0.blocks[tls_0.blockOf[start]]->loop != tls_0.blocks[tls_0.blockOf[pos]]->loop)
        return 0;
    if (NColExternalFlowEntersRange(start, pos, prior->ranges))
        return 0;
    tagNCOLTUPRGN *avail = NColFindFirstOverlappingAvailRegion(reg, start, pos);
    if (!avail || avail->start > start || avail->end < pos)
        return 0;
    for (ExtraAvail *a = tls_0.extra; a; a = a->next) {
        tagSYM *s = a->reg;
        if (reg->home != s->home)
            continue;
        if (reg != s && (reg->offset >= s->size + s->offset || s->offset >= reg->size + reg->offset))
            continue;
        return 0;
    }
    return !NColPhysregUseInRange(other, reg, start, pos);
}
