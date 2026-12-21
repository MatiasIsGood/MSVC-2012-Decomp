// build: ltcg
// Replace region definitions and uses with their lifetime's memory operand.

enum tagMEMPOOL { MP_0 = 0 };

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &, const TupleType &);
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagSYM {
    TupleType type;                 // 0x0
    char pad_4[0x20];
    unsigned long size;             // 0x24
    long offset;                    // 0x28
};

class Tuple {
public:
    char pad_0[0x4];
    Tuple *next;                    // 0x4
    unsigned opcode;                // 0x8
    unsigned char kind;             // 0xc
    char pad_d[0x3];
    TupleType type;                 // 0x10
    char pad_14[0x10];
    tagSYM *sym;                    // 0x24
    char pad_28[0x8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long memDisp;                   // 0x38

    unsigned char get_kind();
    static Tuple *__fastcall ChangeToSym(Tuple *);
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
};

struct NCOLUSE {
    NCOLUSE *next;                  // 0x0
    unsigned position;              // 0x4
};

struct tagNCOLREGION {
    char pad_0[0x14];
    NCOLUSE *defs;                  // 0x14
    NCOLUSE *uses;                  // 0x18
    char pad_1c[0x1c];
    unsigned flags;                 // 0x38
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                    // 0x4
    char pad_8[0x28];
    Tuple *memLeaf;                 // 0x30
    char pad_34[0x18];
    unsigned flags;                 // 0x4c
};

struct TlsState {
    char pad[0xf64c];
    Tuple **tups;                   // 0xf64c (8 + 0xf64c = 0xf654)
};

struct ThreadBlock {
    int pad0[2];
    TlsState state;
};

__declspec(thread) ThreadBlock tls_0;

Tuple *__fastcall NColFindAppearOnList(Tuple *, tagSYM *);
void __fastcall NColTupRemove(Tuple *, unsigned, int);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// As in definition_memory.cpp, the link can see that the copy test ignores its second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

// The accessor at 0x100dfd80 leaves the old symbol in edx intact.
__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

// @ 0x101a5750 open 87% layout: definition and use loop order, TLS base registers and cold destination fixup differ
void __fastcall NColDoReplaceWithMem(tagNCOLREGION *region, tagSYM *sym, tagNCOLLIFETIME *life)
{
    Tuple *mem = life->memLeaf;
    if (!mem) {
        for (NCOLUSE *d = region->defs; d; d = d->next) {
            TlsState *tls = &tls_0.state;
            __assume(tls != 0);
            Tuple *t = tls->tups[d->position];
            Tuple::ChangeToSym(NColFindAppearOnList(t->dst, sym));
            life->flags |= 8;
        }
        for (NCOLUSE *u = region->uses; u; u = u->next) {
            TlsState *tls = &tls_0.state;
            __assume(tls != 0);
            Tuple *t = tls->tups[u->position];
            Tuple::ChangeToSym(NColFindAppearOnList(t->src, sym));
        }
    } else {
        for (NCOLUSE *d = region->defs; d; d = d->next) {
            TlsState *tls = &tls_0.state;
            __assume(tls != 0);
            Tuple *t = tls->tups[d->position];
            Tuple *appear = NColFindAppearOnList(t->dst, sym);
            tagSYM *old = appear->sym;
            Tuple *repl = Tuple::ReplaceDstMemOpt(t, appear, Tuple::Copy(mem, MP_0));
            if (old != sym) {
                repl->type = old->type;
                if (mem->kind == 2)
                    repl->sym = SymMakeEquiv(mem->sym, old->type, old->size, old->offset);
                else
                    repl->memDisp += old->offset;
            }
            life->flags |= 8;
        }
        for (NCOLUSE *u = region->uses; u; u = u->next) {
            unsigned point = u->position;
            TlsState *tls = &tls_0.state;
            __assume(tls != 0);
            Tuple *t = tls->tups[point];
            if (MscIsTupCopy(t, 0) && t->src->kind == 1 &&
                (t->dst->kind == 2 || t->dst->kind == 6) && !Tuple::CmpLeafs(t->dst, mem)) {
                NColTupRemove(t, point, 0);
                continue;
            }

            Tuple *appear = NColFindAppearOnList(t->src, sym);
            tagSYM *old = appear->sym;
            Tuple *repl = Tuple::ReplaceSrcMemOpt(t, appear, Tuple::Copy(mem, MP_0));
            if (old != sym) {
                repl->type = old->type;
                if (mem->get_kind() == 2)
                    repl->sym = SymMakeEquiv(mem->sym, old->type, old->size, old->offset);
                else
                    repl->memDisp += old->offset;
            }
        }
    }
    region->flags |= 8;
}
