// build: ltcg
// consider_initializer: for a symbol whose initializer is being emitted, follow the symbols it
// refers to (records of kinds 2 / 0x12 / 0x14 / 0x1a) and under managed code replace a function
// reference by its descriptor symbol.
struct tagMOD;
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;

struct Record {
    int kind;
    Record *next;
    unsigned long key;
};

struct initil {
    int kind;
    Record *first;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    char *name;                 // 0x04
    tagMOD *module;             // 0x08
    unsigned field_c;           // 0x0c
    char field_10[0x10];
    unsigned flags;             // 0x20
    char field_24[4];
    unsigned hash;              // 0x28
    char field_2c[8];
    unsigned char kind;         // 0x34
    unsigned char field_35;     // 0x35
    unsigned char field_36;     // 0x36
    union {
        initil *initializer;    // 0x37
        unsigned long aliasKey;
    };
    unsigned long flags_3b;     // 0x3b
    char field_3f[0x15];
    unsigned field_54;          // 0x54
    tagCALLGRAPHNODE *node;     // 0x58
    unsigned instantiationFlags; // 0x5c
};
#pragma pack(pop)

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;     // 0x00
    char field_4[8];
    tagCALLGRAPHNODE *callee;   // 0x0c
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;     // 0x00
    tagSYMBOL *symbol;          // 0x04
    int field_8;                // 0x08
    tagCALLGRAPHEDGE *callees;  // 0x0c
};

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char flags_398;    // 0x398
};
extern __declspec(thread) tagGLOBALSTATE *tls_850;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

tagSYMBOL *symlook(unsigned long, tagMOD *);
int to_be_emitted(tagSYMBOL *);
tagSYMBOL *get_nonimport(tagSYMBOL *);
tagSYMBOL *WvmLoGetFuncDescrSym(tagSYMBOL *, char);
void __stdcall MarkForInstantiation(tagSYMBOL *);

static __forceinline unsigned KindOf(tagSYMBOL *sym)
{
    unsigned kind = sym->kind;
    __assume(kind <= 0x20);
    return kind;
}
static __forceinline unsigned char Byte36Of(tagSYMBOL *s)
{
    __assume(s != 0);
    return s->field_36;
}

static __forceinline void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate)
{
    if (!((sym->flags_3b >> 0xf) & 1) || ((sym->flags_3b >> 0xa) & 1) ||
        (sym->instantiationFlags & 0x20))
        return;
    if (Ltcg.value && !propagate) {
        if (sym->field_54 && ((sym->flags_3b >> 0x11) & 1))
            MarkForInstantiation(sym);
        return;
    }
    MarkForInstantiation(sym);
    if (CGnodes.value && sym->node) {
        for (tagCALLGRAPHEDGE *e = sym->node->callees; e; e = e->next) {
            tagSYMBOL *target = e->callee->symbol;
            if (!((target->flags_3b >> 0xa) & 1) && !(target->instantiationFlags & 0x20))
                CgMarkInstantiateAndPropagate(target, 0);
        }
    }
}

// @ 0x1011d550 open 70% layout: PGO block order keeps the cold blocks inline, c2 merges the two field_36 bit tests and the two flags_3b shift tests, frame pad (push ecx vs sub esp,0xc) and regalloc differ
void __fastcall consider_initializer(tagSYMBOL *s, tagMOD *mod)
{
    unsigned char f = Byte36Of(s);
    if ((f >> 1) & 1)
        return;
    if ((Byte36Of(s) >> 2) & 1)
        return;
    initil *init = s->initializer;
    int is19 = init->kind == 0x19;
    Record *p = init->first;
    while (p) {
        if (p->kind == 0x12 || p->kind == 2 || p->kind == 0x1a || p->kind == 0x14) {
            tagSYMBOL *sym = symlook(p->key, mod);
            if (sym->kind == 4) {
                if (!is19 && p->kind != 0x1a && (tls_850->flags_398 & 2) && p->kind != 0x14) {
                    if ((tls_850->flags_398 & 1) ||
                        (!((sym->flags_3b >> 0x11) & 1) && !((sym->flags_3b >> 0x14) & 1))) {
                        sym = WvmLoGetFuncDescrSym(sym, 1);
                        p->key = sym->hash;
                    }
                }
            }
            unsigned kind = KindOf(sym);
            if ((kind == 4 || kind == 1) && ((sym->flags_3b >> 0xa) & 1))
                sym = get_nonimport(sym);
            to_be_emitted(sym);
            if (sym->kind == 4)
                CgMarkInstantiateAndPropagate(sym, 0);
        }
        p = p->next;
    }
}
