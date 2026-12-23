// PpSsaBlockSIMD: look for a SIMD-shaped chain of stores around `t` and
// rewrite the chain into packed instructions.

class TupleType {
public:
    unsigned bits;
};

struct SrcInfo {
    char pad_0[8];
    unsigned char byte8;            // +8
    char pad_9[0x18];
    int reg;                        // +0x20
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    int field_24;                   // 0x24
    SrcInfo *info;                  // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned field_38;              // 0x38
};

struct Chaintbl {
    int chains;                     // 0x00
    int length;                     // 0x04
    Tuple *entries[4][10];          // 0x08
    unsigned field_a8;              // 0xa8
    int minSize;                    // 0xac
    int elementSize;                // 0xb0
    int field_b4[3];                // 0xb4
    Tuple *stores[10];              // 0xc0
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[4];
    unsigned key;                   // 0x14
    char field_18[8];
    unsigned field_20;              // 0x20
    char field_24[4];
    int offset;                     // 0x28
    unsigned field_2c;              // 0x2c
    tagSYM *field_34;               // 0x34
};

struct DefInfo {
    int uses;                       // 0x00
    int field_4;
    int field_8;
};

extern __declspec(thread) DefInfo *tls_114cc;
extern const long long Opcode_dope[];
extern const unsigned char Opcode_oprnum[];
extern const unsigned char RegAttrib[];

struct tagMOD {
    char field_0[0x398];
    unsigned field_398;             // 0x398
};
extern __declspec(thread) tagMOD *tls_850;

void __fastcall InsertBefore(Tuple *where, Tuple *t);

int __fastcall PpSsaIsCandidateStore(Tuple *t);
int __fastcall PpSsaInitChaintbl(Chaintbl *table);
int __fastcall PpSsaFindChainFromStore(Chaintbl *table, Tuple *store, int index);
int __fastcall PpSsaAreMemsCompatible(Tuple *a, Tuple *b, int size);
int __fastcall PpSsaDefInRange(Tuple *t, Tuple *def, Tuple *op);
int __fastcall PpSsaUseInRange(Tuple *t, Tuple *use, Tuple *op);
int __fastcall PpSsaInterferenceCheckChainTable(Chaintbl *table);
int __fastcall PpSsaCanCreatePackedConstLeafChainTable(Chaintbl *table);
int __fastcall PpSsaCanCreatePackedMemLeavesChainTable(Chaintbl *table);
int __fastcall PpSsaCanCreatePackedRegLeafChainTable(Chaintbl *table);
int __fastcall PpSsaStoreForwardingCheckChainTable(Chaintbl *table);
unsigned __fastcall PpSsaGetPackedOpcode(Tuple *t);
void __fastcall PpSsaTupRemove(Tuple *t);
int __fastcall PpSsaBroadcast(Tuple *t, Chaintbl *table);
int __fastcall PpSsaCanSwapSrc2WithSrc1Def(Tuple *t, int perform);
int __fastcall MscIsMisAligned(Tuple *t, int size);
Tuple *__fastcall MakeInstr(unsigned long op, void (__fastcall *insert)(Tuple *, Tuple *), TupleType type, Tuple *where);
Tuple *__fastcall AppendSrc(Tuple *t, Tuple *op);
Tuple *__fastcall AppendDst(Tuple *t, Tuple *op);
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall SsaAddForwardEdge(Tuple *t);
Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
tagSYM *__fastcall RegGetSubReg(tagSYM *base, int subreg, int flag);
void __fastcall set_ssa_DefNo(Tuple *t, unsigned no);
int __fastcall EquivType(TupleType *a, TupleType *b);

extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;
extern TupleType g_103fa2e8;

// @ 0x1007e0e0 open 50% regalloc: the main chain scan and packed-instruction build are transcribed, the packed-leaf rewrite tail and the profile block order are not reproduced
int __fastcall PpSsaBlockSIMD(Tuple *t, Tuple **out)
{
    Chaintbl table;
    int count = 0;
    int idx = 1;
    Tuple *p;
    Tuple *last = 0;

    if (!PpSsaIsCandidateStore(t))
        return 0;
    if (!PpSsaInitChaintbl(&table))
        return 0;
    if (!PpSsaFindChainFromStore(&table, t, 0))
        return 0;

    for (p = t->next; p; p = p->next) {
        if (!(p->flags & 1))
            continue;
        if (p->field_2c != t->field_2c)
            break;
        if (count++ > 0x32)
            break;
        if (t->opcode != p->opcode)
            continue;
        unsigned short ax = t->type.bits;
        ax ^= p->type.bits;
        if ((ax & 0xfff) != 0)
            continue;
        if (!PpSsaIsCandidateStore(p))
            break;
        if (!PpSsaAreMemsCompatible(t->dst, p->dst, table.minSize))
            break;
        if (!PpSsaFindChainFromStore(&table, p, idx))
            return 0;
        idx++;
        if (table.length != 1)
            break;
        if (PpSsaDefInRange(t, p->dst, (Tuple *)p->prev))
            return 0;
        if (PpSsaUseInRange(t, p->dst, (Tuple *)p->prev))
            return 0;
        if (table.elementSize * table.chains != table.minSize)
            break;
        if (tls_850->field_398 & 0x40)
            break;
        if (table.elementSize * table.chains != table.minSize)
            return 0;
        if (!PpSsaInterferenceCheckChainTable(&table))
            return 0;
        unsigned cls = (t->type.bits >> 12) & 0x1f;
        if (((1u << cls) & 0x1e) != 0) {
            if (!PpSsaCanCreatePackedConstLeafChainTable(&table))
                return 0;
            if (!PpSsaCanCreatePackedMemLeavesChainTable(&table))
                return 0;
            if (!PpSsaStoreForwardingCheckChainTable(&table))
                return 0;
        } else {
            if (!PpSsaCanCreatePackedRegLeafChainTable(&table))
                return 0;
        }
        break;
    }

    int n = table.length - 1;
    Tuple *result = 0;
    count = 0;
    for (; n >= 0; n--) {
        Tuple *entry = table.entries[table.field_b4[0]][n];
        unsigned op = PpSsaGetPackedOpcode(entry);
        Tuple *where = ((Tuple **)&table.field_b4[2])[-n];
        Tuple *made = MakeInstr(op, InsertBefore, *(TupleType *)&table.field_a8, where);
        made->line = entry->line;
        made->field_2c = entry->field_2c;
        Tuple *src = entry->src;
        unsigned cls2 = (src->type.bits >> 12) & 0x1f;
        if (cls2 == 5 || EquivType(&src->type, &g_103e7370) ||
            EquivType(&src->type, &g_103e736c) || EquivType(&src->type, &g_103e7368))
            continue;
        if (cls2 == 0xc || cls2 == 0xd || cls2 == 0xe)
            continue;
        AppendSrc(made, (Tuple *)table.field_a8);
        SsaAddAllUses(made);
        if (count == 0)
            result = made;
        count = 0;
    }

    {
        Tuple *s = t->src;
        Tuple *phys;
        if (s->info && s->info->byte8 == 1) {
            tagSYM *sub = RegGetSubReg(((tagSYM *)s->info)->base, table.minSize << 3, 0);
            phys = MakePhysReg(sub->field_20, *(TupleType *)&table.field_a8);
            set_ssa_DefNo(phys, 0);
            phys->field_14 &= ~3u;
            phys->prev = (Tuple *)count;
        } else {
            int bc = PpSsaBroadcast(s, &table);
            tagSYM *sub = RegGetSubReg(((tagSYM *)s->info)->base, table.minSize << 3, 0);
            phys = MakePhysReg(sub->field_20, *(TupleType *)&table.field_a8);
            set_ssa_DefNo(phys, 0);
            phys->field_14 = (phys->field_14 & ~1u) | 2;
            phys->prev = (Tuple *)idx;
            AppendDst(phys, (Tuple *)idx);
            SsaAddForwardEdge(phys);
            (void)bc;
        }
    }
    if (table.chains > 0) {
        for (int i = 0; i < table.chains; i++)
            PpSsaTupRemove(table.entries[i][0]);
    }
    *out = result;
    return 1;
}



