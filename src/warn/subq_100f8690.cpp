// C4702 unreachable code: one warning per source line of unreachable instructions.

struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    TupleType type;                                 // +0
    tagSYMBOL *symbol;                              // +4
    unsigned char kind;                             // +8
    char field_9[3];
    tagSYM *root, *next;                             // +0xc, +0x10
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; Tuple *condSetterList; Tuple *inlineList; };
    int field_40;
    int field_44;
    unsigned short intrinNum;
    unsigned short field_4a;

    unsigned char get_kind();
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char a);
};

struct tagBLOCK {
    tagBLOCK *next, *prev;
    void *incoming, *outgoing;
    char field_10[8];
    unsigned flags;
    Tuple *marker, *last;
};

struct tagFLOWGRAPH { tagBLOCK *first, *last; };

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x3c];
    unsigned long lineBase;                         // 0x48
    char field_4c[0x98];
    unsigned flags_e4;                              // 0xe4
};

struct tagSBV {
    unsigned long firstBit;
    unsigned low;
    unsigned high;
    tagSBV *next;
};

struct tagBV {
    union {
        unsigned __int64 *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

enum tagMEMPOOL : int;

struct InlinedFrame {
    InlinedFrame *outer;
    int field_4;
    unsigned long line;
};
struct tagLINERANGE {
    char field_0[0x1c];
    InlinedFrame *frame;
};

tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvAlloc(tagBV *bv);
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned long bit);
tagLINERANGE *LinVirtualToLineRange(unsigned long line);
unsigned long TupGetFlatLineNumber(Tuple *t);
void __cdecl warning(unsigned, int, ...);

extern __declspec(thread) unsigned tls_dcbc;
extern __declspec(thread) unsigned long tls_dcb0;
extern int tls_index;
extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 g_100013b4[];

__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

// SbvGetOrAddNode, inlined as the original does; the refill stays a call.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    unsigned index = bit & 63;
    node->low |= (unsigned)BIT_masks[index];
    node->high |= (unsigned)g_100013b4[index];
}

static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned bits = (1u << t->kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline unsigned long FlatLine(Tuple *t)
{
    unsigned long line = t->line;
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (range) {
        for (InlinedFrame *f = range->frame; f; f = f->outer)
            line = f->line;
        return line;
    }
    return 0;
}

// @ 0x100f8690 open 90% regalloc: the prologue saves ebx early (original: `and [ebp-0x14],0` first, ebx/edi pushed after the null test), func/flags/line live in different slots and the operand walk around t->get_kind() has another shape (the dst pass is duplicated); the line scan, kind filter and inlined SbvSetBit blocks are reproduced
void __fastcall WrnUnreachable(tagFUNC *func)
{
    tagBV *seen = BvAllocPbv((tagMEMPOOL)8);
    seen->pool = 8;
    int inTry = 0, inDis2 = 0, asmChecked = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        unsigned long line = 0;
        for (Tuple *t = b->marker->next; t != b->last; t = t->next) {
            switch (t->opcode) {
            case 0x5a3: {
                inTry = 1;
                Tuple *u = t->next;
                while (u->opcode != 0x5a4 && !u->line)
                    u = u->next;
                if (u && u->line)
                    line = FlatLine(u);
                continue;
            }
            case 0x5a4:
                inTry = 0;
                break;
            case 0x5a7:
                inDis2 = 1;
                break;
            case 0x5a8:
                inDis2 = 0;
                break;
            }
            if (inTry == 1 || inDis2)
                continue;
            if (b->flags & 1)
                continue;
            if (!(t->flags & 1) || t->opcode == 0x52b || kindMask(t, 0xa0000) != 0)
                continue;
            if (t->kind == 0x14 || t->opcode == 0x50d || t->opcode == 0x524) {
                if (line)
                    SetBit(seen, line);
                continue;
            }
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = func->lineBase + t->line;
            if ((func->flags_e4 & 0x40) && !asmChecked) {
                for (Tuple *p = func->graph->first->marker; p; p = p->next) {
                    if (p->kind != 0x15 || p->opcode != 0x555)
                        continue;
                    for (Tuple *q = (Tuple *)p->field_3c; q; q = q->next)
                        if (kindMask(q, 0xa0000))
                            return;
                }
                asmChecked = 1;
            }
            if (func->flags_e4 & 0x4000000) {
                int inFilter = 0;
                Tuple *p = func->graph->first->marker;
                if (p) {
                    do {
                        int fop = p->opcode - 0x573;
                        if (fop == 0)
                            inFilter = 1;
                        else if (fop == 2)
                            inFilter = 0;
                    } while (p != t && (p = p->next) != 0);
                    if (inFilter)
                        break;
                }
            }
            if (t->get_kind() != 0xe || t->intrinNum != 0x6e6) {
                Tuple *l = t->src;
                int pass = 0, hit = 0;
                for (;;) {
                    if (!l) {
                        if (pass++)
                            break;
                        l = t->dst;
                        if (!l)
                            break;
                    }
                    if (t->get_kind() == 0xe) {
                        if (l != t->src)
                            break;
                    } else if (kindMask(l, 0x1e) && l->sym->root->symbol) {
                        hit = 1;
                        break;
                    }
                    l = l->next;
                }
                line = TupGetFlatLineNumber(t);
                if (!(hit || Tuple::QuerySideEffectHelper(t, 1)) || !line)
                    continue;
                if (!SbvTestAndSetBit(seen, line)) {
                    warning(4, 0x2be);
                    break;
                }
            }
        }
    }
}









