// Assign stack element numbers and flag the kind-five subset for coloring.
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags, flags_a;
    char pad_b[0x29];
    tagSYM *next;
    char pad_38[8];
    unsigned slot;
    unsigned char flags44;
};
struct tagSBV {
    unsigned base, low, high;
    tagSBV *next;
};
struct tagBV {
    tagSBV *head;
};
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];
tagSBV *__fastcall SbvAlloc(tagBV *);
class StackPack {
    char pad_0[0x14];
    unsigned char mark;
    char pad_15[3];
    tagBV *allocated;
    tagSYM *first;
    tagSYM **elements;
    unsigned count;
    char pad_28[4];
    unsigned markedCount;
protected:
    void EnumerateStackElements();
};

// @ 0x100918e0 open 93% schedule: the node advance and null tests are shared differently before allocating a sparse node
void StackPack::EnumerateStackElements()
{
    for (tagSYM *s = first; s; s = s->next) {
        unsigned index = count++;
        elements[index] = s;
        if (s->kind == 5) {
            unsigned base = index & ~63u;
            tagSBV **link = &allocated->head;
            tagSBV *p = *link;
            while (p && p->base < base) {
                link = &p->next;
                p = *link;
            }
            if (!p || p->base != base) {
                p = SbvAlloc(allocated);
                p->base = base;
                p->next = *link;
                *link = p;
            }
            unsigned bit = index & 63;
            p->low |= (unsigned)BIT_masks[bit];
            p->high |= g_100013b4[bit * 2];
            ++markedCount;
        }
        s->slot = index;
        if (mark && !(s->flags44 & 1))
            s->flags_a |= 4;
    }
}
