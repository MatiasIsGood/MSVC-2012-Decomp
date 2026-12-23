// @ 0x1015c110 open 77% regalloc: the TLS state base is held in ebx instead of a stack slot and the loop cursor/member registers differ; the equivalence-class logic matches
// At most one member of an equivalence class may stay an induction variable; drop the others,
// keeping the one with more uses. Returns nonzero when something was dropped. globlopt.obj.
struct tagSBV;
struct tagSYM;
struct tagBLOCK;
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    char field_8[4];
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    char field_e[2];
    int type;                      // 0x10
    char field_14[0x10];
    tagSYM *sym;                   // 0x24
    char field_28[8];
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                  // 0x0c
    char field_10[0x18];
    unsigned offset;               // 0x28
    char field_2c[0x34];
    void *uses;                    // 0x60
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;                // 0x14
    tagBLOCK *tail;                // 0x18
};
struct tagSBVITER {
    unsigned __int64 bits;
};

extern __declspec(thread) unsigned tls_dd88;    // LoptMustBeInductionVariable
extern __declspec(thread) tagSBV *tls_dd8c;     // LoptInductionVariable
unsigned SbvNextEx(tagSBV *, tagSBVITER *);
tagSYM *SymKeyToSym(unsigned);
int GoptListCount(void *);
void SbvClrBit(tagSBV *, unsigned);

// o is another member of s's class at the same offset: keep one induction variable of the two.
static __forceinline int CheckEquivVar(Tuple *o, tagSYM *s, unsigned k)
{
    tagSYM *os;
    if (o->kind != 2 || (os = o->sym) == 0 || s->base != os->base || s == os
        || s->offset != os->offset)
        return 0;
    unsigned must = tls_dd88;
    if (must == (unsigned)-1 || must == k) {
        tls_dd88 = k;
        return 0;
    }
    int nUses = GoptListCount(s->uses);
    int nOther = GoptListCount(SymKeyToSym(must)->uses);
    if (nUses > nOther) {
        SbvClrBit(tls_dd8c, must);
        tls_dd88 = k;
    } else
        SbvClrBit(tls_dd8c, k);
    return 1;
}

int __fastcall LoptCheckEquivClassVars(tagLOOP *loop)
{
    tagSBVITER it;
    unsigned k;
    int changed = 0;

    tls_dd88 = (unsigned)-1;
    k = SbvNextEx(tls_dd8c, &it);
    if (k != (unsigned)-1) {
        do {
            tagSYM *s = SymKeyToSym(k);
            tagBLOCK *blk;
            for (blk = loop->head; blk != (tagBLOCK *)loop->tail->next; blk = blk->next) {
                Tuple *t;
                for (t = blk->first->next; t != blk->end; t = t->next) {
                    Tuple *o;
                    if (!(t->flags & 1))
                        continue;
                    for (o = t->src; o; o = o->next)
                        changed = changed || CheckEquivVar(o, s, k);
                    for (o = t->dst; o; o = o->next)
                        changed = changed || CheckEquivVar(o, s, k);
                }
            }
            k = SbvNextEx(0, &it);
        } while (k != (unsigned)-1);
    }
    return changed;
}


