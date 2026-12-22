// Replace legal dead-store candidates on both operand lists. Keep the next
// links before each edit since the tuple routines splice the current entry out.
struct tagSYM;
class TupleType { public: unsigned bits; };
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[2];
    TupleType type;
    char pad_14[0x10];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    Tuple *dst;

    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
};
struct RenamePair {
    tagSYM *original;
    tagSYM *preferred;
    tagSYM *alternate;
};
struct tagSYM {
    char pad_0[8];
    unsigned char storage;
    char pad_9[0x38-9];
    RenamePair *rename;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct BlockList { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { char pad_0[8]; BlockList *blocks; };

int NColDdsStillLegal(tagSYM *);
extern unsigned long g_100025b8[];

static __forceinline void RenameOperands(Tuple *t, Tuple *op, bool src)
{
    while (op) {
        Tuple *next = op->next;
        if (op->kind == 2 && NColDdsStillLegal(op->sym)) {
            RenamePair *pair = op->sym->rename;
            tagSYM *sym = pair->preferred ? pair->preferred : pair->alternate;
            Tuple *replacement = Tuple::MakeSym(g_100025b8[sym->storage], op->type, sym);
            if (src)
                Tuple::ReplaceSrcMemOpt(t, op, replacement);
            else
                Tuple::ReplaceDstMemOpt(t, op, replacement);
        }
        op = next;
    }
}

// @ 0x1017b000 open 90% regalloc: symbol reloading after NColDdsStillLegal and cold destination replacement
void NColDdsRenameCandidates(tagFUNC *func)
{
    Tuple *stop = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != stop; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        if (t->dst && t->dst->kind == 2 && NColDdsStillLegal(t->dst->sym)) {
            Tuple::Remove(t, 0);
            continue;
        }
        RenameOperands(t, t->src, true);
        RenameOperands(t, t->dst, false);
    }
}
