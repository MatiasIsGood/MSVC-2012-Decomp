// Fold a symbol load into its register lifetime when every definition agrees.
struct tagSYM;
struct tagBLOCK;
enum tagMEMPOOL { DefaultPool = 0 };

class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    char field_28[8];
    Tuple *src, *dst;
    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind, flags;
    char field_a[2];
    tagSYM *home;
    char field_10[0x28];
    int candidate, field_3c, field_40;
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    Tuple *insertAt, *definition;
    tagBLOCK *from, *to;
    unsigned position;
    int field_18;
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char field_8[0xc];
    tagNCOLTUPNUMLIST *defs, *uses, *positions;
    char field_20[0x10];
    Tuple *loadSrc;
    tagNCOLLOAD *loads;
    char field_38[8];
    unsigned start, end, field_48, flags;
};
struct LoadState {
    char field_0[0xf650];
    tagBLOCK **blocks;
    Tuple **tuples;
};
extern __declspec(thread) LoadState tls_0;
extern const TupleType g_103fa314, g_103fa318, g_103fa31c;
int NColAttemptToReuseParamHome(tagNCOLLIFETIME *);
int MscIsTupCopy(Tuple *, int);
unsigned char MscAvoidGlobalRefetching(Tuple *);
int NColMemOprModifiedInLife(Tuple *, tagNCOLLIFETIME *, tagSYM *);
void NColRemoveFromTupList(tagNCOLTUPNUMLIST **, unsigned);
void NColTupRemove(Tuple *, unsigned, int);
char *getmem(unsigned, unsigned);

template<bool Reload> static __forceinline int inSmallRegisterClass(TupleType &type)
{
    if (TupleType::EquivType(type, g_103fa314) ||
        TupleType::EquivType(type, g_103fa318) ||
        TupleType::EquivType(type, g_103fa31c))
        return 1;
    if (Reload) {
        const volatile unsigned &bits = type.bits;
        return ((bits & 0x1f000) == 0xc000 && ((unsigned short)type.bits & 0xfff) <= 16) ||
               ((bits & 0x1f000) == 0xd000 && ((unsigned short)type.bits & 0xfff) <= 16) ||
               ((bits & 0x1f000) == 0xe000 && ((unsigned short)type.bits & 0xfff) <= 16);
    }
    unsigned kind = (type.bits >> 12) & 0x1f;
    return (kind == 12 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (kind == 13 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (kind == 14 && ((unsigned short)type.bits & 0xfff) <= 16);
}

// The store checks read the source kind once for the copy and again for the symbol.
static __forceinline unsigned char sourceKind(Tuple *store)
{
    __assume(store->src != 0);
    return store->src->kind;
}

static __forceinline bool memoryOperand(Tuple *operand)
{
    unsigned char kind = operand->kind;
    return kind == 2 || kind == 6;
}

static __forceinline Tuple *nextAfterDefinition(Tuple *def)
{
    Tuple *t = def->next;
    while (t->opcode == 0x577)
        t = t->next;
    return t;
}

static __forceinline bool loadsFrom(Tuple *t, Tuple *memory)
{
    return MscIsTupCopy(t, 0) && t->dst->kind == 1 && memoryOperand(t->src) &&
           !t->dst->next && !Tuple::CmpLeafs(t->src, memory);
}

// @ 0x10066cc0 open 93% frame: the build reserves 0x18 bytes for locals instead of 0x14 and keeps the copy checks inline
void NColCheckCanUseLoadedMemOpr(tagNCOLLIFETIME *life)
{
    if (!life->uses || NColAttemptToReuseParamHome(life))
        return;

    tagSYM *sym = life->sym;
    Tuple *first = tls_0.tuples[life->defs->position];
    Tuple *dst = first->dst;
    if (!dst || dst->kind != 1 || dst->sym != sym)
        return;

    Tuple *memory;
    if (MscIsTupCopy(first, 0) && dst->kind == 1 && (first->src->kind == 6 || first->src->kind == 2) && !dst->next) {
        memory = first->src;
    } else {
        Tuple *store = nextAfterDefinition(first);
        if (!MscIsTupCopy(store, 0) || sourceKind(store) != 1 || !memoryOperand(store->dst) ||
            store->src->kind != 1 || store->src->sym != sym)
            return;
        memory = store->dst;
    }
    if ((((unsigned short)dst->type.bits ^ (unsigned short)memory->type.bits) & 0xfff) || memory->kind != 2)
        return;
    int loadClass = inSmallRegisterClass<true>(memory->sym->type);
    if (loadClass != inSmallRegisterClass<false>(sym->type))
        return;
    if (memory == first->src && MscAvoidGlobalRefetching(memory))
        return;

    tagSYM *home = memory->sym->home;
    if (home->candidate)
        return;
    if (home->field_40 != 1 || (home->kind != 5 && home->kind != 4 &&
        home->kind != 3 && home->kind != 6) || (home->flags & 2)) {
        for (tagNCOLTUPNUMLIST *p = life->defs; p; p = p->next) {
            Tuple *def = tls_0.tuples[p->position];
            if (loadsFrom(def, memory))
                continue;
            Tuple *store = nextAfterDefinition(def);
            if (!MscIsTupCopy(store, 0) || sourceKind(store) != 1 || !memoryOperand(store->dst) ||
                Tuple::CmpLeafs(store->dst, memory) ||
                store->src->kind != 1 || store->src->sym != sym)
                return;
        }
    }
    if (NColMemOprModifiedInLife(memory, life, life->sym))
        return;

    Tuple *saved = Tuple::Copy(memory, DefaultPool);
    life->loadSrc = saved;
    home->field_40 = 2;

    // Detach the loads, retaining the other definitions and recording each removed position.
    tagNCOLTUPNUMLIST *prev = 0;
    for (tagNCOLTUPNUMLIST *p = life->defs; p; ) {
        tagNCOLTUPNUMLIST *next = p->next;
        unsigned pos = p->position;
        Tuple *def = tls_0.tuples[pos];
        if (loadsFrom(def, saved)) {
            if (prev)
                prev->next = next;
            else
                life->defs = next;
            NColRemoveFromTupList(&life->positions, pos);
            if (life->start == pos)
                life->start = life->positions->position;
            if (life->end == pos) {
                tagNCOLTUPNUMLIST *tail = life->positions;
                while (tail->next)
                    tail = tail->next;
                life->end = tail->position;
            }
            NColTupRemove(def, pos, 0);
            tagNCOLLOAD *load = (tagNCOLLOAD *)getmem(8, sizeof(tagNCOLLOAD));
            load->position = pos;
            load->from = tls_0.blocks[pos];
            load->to = tls_0.blocks[pos];
            load->next = life->loads;
            life->loads = load;
            life->flags |= 8;
        } else {
            prev = p;
        }
        p = next;
    }
}
