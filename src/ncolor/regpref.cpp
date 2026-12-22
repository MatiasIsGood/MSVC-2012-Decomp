struct tagSYM {
    char pad_0[0x20];
    unsigned number;
};
struct PrefRange {
    PrefRange *next, *prev;
    unsigned start, field_c;
};
struct tagNCOLLIFETIME {
    char pad_0[0x38];
    tagSYM *reg;
    PrefRange *pref;
};
char *getmem(unsigned, unsigned);
extern __declspec(thread) PrefRange **tls_f6a0;

// @ 0x101850c0 forced 0,1,10,2,3,4,5,6,7,8,9; reg t216 edx; reg t217 edi
void NColAddRegPrefRange(tagNCOLLIFETIME *life, unsigned start, unsigned value)
{
    tagSYM *reg = life->reg;
    PrefRange *n = (PrefRange *)getmem(8, sizeof(PrefRange));
    life->pref = n;
    n->field_c = value;
    n->start = start;
    PrefRange *cur = tls_f6a0[reg->number];
    if (!cur) {
        tls_f6a0[reg->number] = n;
        return;
    }
    do {
        PrefRange *next = cur->next;
        if (!next) {
            if (cur->start < start) {
                n->prev = cur;
                cur->next = n;
                return;
            }
            break;
        }
        if (cur->start >= start)
            break;
        cur = next;
    } while (cur);
    n->next = cur;
    if (cur->prev) {
        n->prev = cur->prev;
        cur->prev->next = n;
    }
    cur->prev = n;
}
