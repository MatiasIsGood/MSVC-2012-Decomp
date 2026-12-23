// Functions from misc.obj, ptinl.obj and ltcg.obj.
// build: /GS
#include <stdio.h>
#include <stdlib.h>

// ---- misc.obj: MscStringCopy ----

struct tagFUNC;
struct tagSYMBOL;
struct tagBV;
class Tuple;

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    tagSYM *next;                                   // 0x00
    tagSYM *next2;                                  // 0x04
    tagSYM *field_8;                                // 0x08
    tagSYM *field_c;                                // 0x0c
    char field_10[8];                               // 0x10
    union {
        Tuple *definition;                          // 0x18
        unsigned char flags_18;                     // 0x18
    };
    char field_19[0x10];                            // 0x1c: the union takes four bytes
    tagBV *field_2c;                                // 0x2c
    tagBV *field_30;                                // 0x30
    tagBV *field_34;                                // 0x34
    tagBV *field_38;                                // 0x38
    tagBV *field_3c;                                // 0x3c
    tagBV *field_40;                                // 0x40
    tagBV *field_44;                                // 0x44
    tagBV *field_48;                                // 0x48
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *field_1c;                                 // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static void ChangeSDSUtoSDMU(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnaryNoDst(unsigned opcode, TupleType type, Tuple *a,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    // The same maker is called with three, four and six arguments in this function; the extra arguments are
    // optional in the original's source.
    static Tuple *MakeUnary(unsigned opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned opcode, TupleType type, Tuple *a, Tuple *b);
    static Tuple *MakeUnary(unsigned opcode, TupleType type, Tuple *a);
    static Tuple *MakeIndir(unsigned opcode, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned n, unsigned char cc, void (__fastcall *fn)(Tuple *, Tuple *),
                            Tuple *where);
    static Tuple *MakeTmpBinary(unsigned opcode, TupleType type, Tuple *a, Tuple *b);
    static Tuple *MakeTmpCompare(unsigned opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *Copy(Tuple *t, int pool);
    static void Unlink(Tuple *t);
    static void Free(Tuple *t);
};

extern TupleType g_103e8178;
extern TupleType g_103e8174;

int MapOpcode(unsigned op);
tagSYMBOL *funcnewlabel(tagFUNC *func);

// @ 0x1016c410 open 89% regalloc: the constant pool is rematerialized in ebx where the original keeps it an immediate, and the opcode map reloads sym->definition; the frame is one slot smaller
Tuple *__fastcall MscStringCopy(tagFUNC *a, Tuple *f, int bArg)
{
    // The public name types the third parameter as an int, but the body walks it as a tuple.
    Tuple *b = (Tuple *)bArg;
    TupleType type;
    Tuple *x, *tmp, *label, *oldDst;
    int pool;

    if (b) {
        type = g_103e8174;
        pool = 2;
    } else {
        type = g_103e8178;
        pool = 1;
        b = f->src;
    }
    x = b->next;
    x->sym->definition->opcode = MapOpcode(0x510);
    Tuple::ChangeSDSUtoSDMU(x->sym->definition);
    b->sym->definition->opcode = MapOpcode(0x510);
    Tuple::ChangeSDSUtoSDMU(b->sym->definition);

    Tuple *u = Tuple::MakeUnaryNoDst(0x510, type, b, Tuple::InsertBefore, f);
    oldDst = f->dst;
    u->dst = oldDst;
    f->dst = 0;
    tmp = Tuple::MakeTmpVar(type);
    label = Tuple::MakeLabel(funcnewlabel(a));
    Tuple::InsertBefore(f, label);

    Tuple *ind = Tuple::MakeIndir(0x4fe, type, 0, 0, x, 0, 0, 0xff, Tuple::InsertBefore, f);
    Tuple::MakeUnary(0x510, type, tmp, ind);
    ind = Tuple::MakeIndir(0x4fe, type, 0, 0, b, 0, 0, 0xff, Tuple::InsertBefore, f);
    Tuple::MakeUnary(0x510, type, ind);

    Tuple *k = Tuple::MakeIntConst(x->type, pool);
    Tuple *m = Tuple::MakeTmpBinary(0x52c, x->type, x, k);
    Tuple::MakeUnary(0x510, x->type, x, m->dst, Tuple::InsertBefore, f);

    k = Tuple::MakeIntConst(b->type, pool);
    m = Tuple::MakeTmpBinary(0x52c, b->type, b, k);
    Tuple::MakeUnary(0x510, b->type, b, m->dst, Tuple::InsertBefore, f);

    Tuple *zero = Tuple::MakeIntConst(type, 0);
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, tmp, zero, Tuple::InsertBefore, f);
    Tuple::MakeBranch(0x546, 2, label, cmp->dst, cmp, Tuple::InsertBefore, f);

    Tuple *copy = Tuple::Copy(oldDst, 0);
    Tuple::InsertBefore(f, copy);
    Tuple::Unlink(f);
    Tuple::Free(f);
    return copy;
}

// ---- ptinl.obj: PtInlIterateParamSets ----

struct tagBV;

struct tagFLOWGRAPH {
    tagSYM *first;                                  // 0x00
    tagSYM *last;                                   // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                            // 0x08
};

struct tagBV {
    int field_0;                                    // 0x00
    unsigned char field_4;                          // 0x04
    char field_5[3];
};

tagBV *SbvCreateFrom(tagBV *bv);
tagBV *BvAllocPbv(int size);
void SbvFreeList(tagBV *bv);
void SbvOr(tagBV *a, tagBV *b);
void SbvMinus(tagBV *a, tagBV *b);
unsigned char SbvCmp(tagBV *a, tagBV *b);
void SbvCopy(tagBV *a, tagBV *b);
void SbvFree(tagBV *bv);

// @ 0x1017f360 open 97% layout: c2 rotates the walks and the four fixpoint loops (test at the bottom) and keeps one stack slot more
void __fastcall PtInlIterateParamSets(tagFUNC *func)
{
    tagSYM *p;

    for (p = func->graph->first; p; p = p->next) {
        if (p->flags_18 & 2)
            p->field_48 = SbvCreateFrom(p->field_30);
        if (p->flags_18 & 1)
            p->field_3c = SbvCreateFrom(p->field_2c);
    }

    tagBV *set = BvAllocPbv(9);
    set->field_4 = 9;
    int changed;

    do {
        changed = 0;
        for (p = func->graph->last; p; p = p->next2) {
            if (p->flags_18 & 2) {
                SbvFreeList(set);
                for (tagSYM *x = p->field_c; x; x = x->next)
                    SbvOr(set, x->field_c->field_48);
                SbvMinus(set, p->field_34);
                SbvOr(set, p->field_30);
                if (!SbvCmp(set, p->field_48)) {
                    SbvCopy(p->field_48, set);
                    changed = 1;
                }
            }
        }
    } while (changed);

    do {
        changed = 0;
        for (p = func->graph->first; p; p = p->next) {
            if (p->flags_18 & 1) {
                SbvFreeList(set);
                for (tagSYM *x = p->field_8; x; x = x->next2) {
                    tagSYM *q = x->field_8;
                    if (q->flags_18 & 1)
                        SbvOr(set, q->field_3c);
                }
                SbvMinus(set, p->field_44);
                SbvOr(set, p->field_2c);
                if (!SbvCmp(set, p->field_3c)) {
                    SbvCopy(p->field_3c, set);
                    changed = 1;
                }
            }
        }
    } while (changed);

    do {
        changed = 0;
        for (p = func->graph->first; p; p = p->next) {
            if (p->flags_18 & 1) {
                SbvFreeList(set);
                for (tagSYM *x = p->field_8; x; x = x->next2) {
                    tagSYM *q = x->field_8;
                    if (q->flags_18 & 1)
                        SbvOr(set, q->field_44);
                }
                SbvOr(set, p->field_44);
                if (!SbvCmp(set, p->field_44)) {
                    SbvCopy(p->field_44, set);
                    changed = 1;
                }
            }
        }
    } while (changed);

    do {
        changed = 0;
        for (p = func->graph->last; p; p = p->next2) {
            if (p->flags_18 & 2) {
                SbvFreeList(set);
                for (tagSYM *x = p->field_c; x; x = x->next2)
                    SbvOr(set, x->field_c->field_40);
                SbvOr(set, p->field_40);
                if (!SbvCmp(set, p->field_40)) {
                    SbvCopy(p->field_40, set);
                    changed = 1;
                }
            }
        }
    } while (changed);

    SbvFree(set);
}

// ---- ltcg.obj: LtcgCilToObj ----

struct tagILMAP {
    char *start;                                    // 0x00
    char *cur;                                      // 0x04
    int end;                                        // 0x08
    char field_c[0x10];
};

struct tagPchIo {
    int field_0;                                    // 0x00
    int field_4;                                    // 0x04
};

struct tagObjTuple {
    char field_0[0x18];
    int field_18;                                   // 0x18
};

// The option byte at 0x103e7760 is read whole and byte by byte, so both views are named.
union tagOptByte {
    unsigned whole;
    unsigned char bytes[4];
};

extern unsigned g_103e73ac;                         // Basename
extern union tagOptByte g_103e7760;
extern unsigned g_103e775c;
extern int g_103e771c;
extern int g_103e78e8;                              // IsCorModule
extern int g_103e7f90;
extern int g_103e786c;                              // ECoff
extern char *g_103e7678;
extern char g_100176e0[], g_100176e8[], g_100176f4[], g_100176f8[], g_10017700[], g_10017704[];
extern char g_1001770c[], g_10017710[], g_10017718[], g_1001771c[], g_10017720[], g_10017728[];
extern char g_100163bc[], g_100163f4[], g_10016770[];
extern int g_103e73c8;

void *p2malloc(unsigned size);
int ilmap_open(char *base, char *name, tagILMAP *map);
void read_gloil_header(tagILMAP *map);
void ilmap_close(tagILMAP *map);
tagPchIo *ModGetPchData(int *state);
void nread(tagPchIo *io, unsigned size, void *buf);
unsigned short *p2wcsdup(unsigned short *s);
void ModReleasePchs();
int UncMaxStrLenInCodepage(unsigned short *s, unsigned cp);
void obj_start();
void coff_directive(char *name, char *value, int flag);
void CilWriteFlags(int count, char **names);
FILE *il_file(unsigned base, char *name);
tagObjTuple *CilToObj(FILE *file, char *name, int pool);
void IfilePutNbytes(void *data, unsigned n, int flag);

__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const unsigned short *, int,
                                                       char *, int, const char *, int *);
__declspec(dllimport) int __stdcall imp_wfullpath(unsigned short *dst, const unsigned short *src, int max);

// @ 0x1012e490 open 78% frame: 8 bytes more stack, and the saved pointers and the 0x46/0x6f tests keep different registers
void __fastcall LtcgCilToObj(int count, unsigned short **names)
{
    char **out = (char **)p2malloc(count * 4);
    tagILMAP map;
    int pool = 0;
    unsigned short *pchName = 0;

    g_103e786c = 0;
    ilmap_open((char *)g_103e73ac, g_100176e0, &map);
    read_gloil_header(&map);
    if (g_103e7760.bytes[0] & 0x10) {
        tagPchIo *io = ModGetPchData(&g_103e73c8);
        io->field_0 = io->field_4;
        char header[0x58];
        nread(io, 0x58, header);
        pool = *(int *)(header + 0x38) + *(int *)(header + 0x2c) + *(int *)(header + 0x34)
             + *(int *)(header + 0x28) + *(int *)(header + 0x30) + *(int *)(header + 0x40);
        pchName = p2wcsdup(*(unsigned short **)(g_103e7678 + 0x14));
        ModReleasePchs();
    }
    ilmap_close(&map);

    if (count > 0) {
        int diff = (char *)out - (char *)names;
        int left = count;
        unsigned short **p = names;
        char **o = out;
        do {
            unsigned short *s = *p;
            if (s[1] == 0x46 && s[2] == 0x6f) {
                unsigned short full[0x104 + 3];
                full[0] = 0x2d;
                full[1] = 0x46;
                full[2] = 0x6f;
                imp_wfullpath(full + 3, s + 3, 0x104);
                s = full;
            }
            int len = UncMaxStrLenInCodepage(s, 0xfde9);
            if (len >= 0x31e)
                len = 0x31e;
            else
                len = UncMaxStrLenInCodepage(s, 0xfde9);
            *o = (char *)p2malloc(len);
            WideCharToMultiByte(0xfde9, 0, s, -1, *o, len, 0, 0);
            ++p;
            ++o;
        } while (--left);
    }

    obj_start();
    coff_directive(g_100176e8, out[0], 0);
    CilWriteFlags(count, out);
    for (int i = 0; i < count; ++i)
        free(out[i]);

    FILE *file = il_file(g_103e73ac, g_100176e0);
    CilToObj(file, g_100176f4, 0);
    fclose(file);

    file = il_file(g_103e73ac, g_100176f8);
    tagObjTuple *t = CilToObj(file, g_10017700, 0);
    fclose(file);
    unsigned char byte = 0xf;
    IfilePutNbytes(&byte, 1, 0);
    ++t->field_18;

    file = il_file(g_103e73ac, g_10017704);
    CilToObj(file, g_1001770c, 0);
    fclose(file);
    file = il_file(g_103e73ac, g_10017710);
    CilToObj(file, g_10017718, 0);
    fclose(file);

    unsigned opt = g_103e7760.whole;
    g_103e7f90 = 0;
    if (((opt & 8) && (int)opt >= 0) || g_103e78e8) {
        file = il_file(g_103e73ac, g_100163f4);
        g_103e7f90 = (int)CilToObj(file, g_1001771c, 0);
        fclose(file);
        opt = g_103e7760.whole;
    }
    if ((g_103e775c & 0x1000) || g_103e771c) {
        file = il_file(g_103e73ac, g_10017720);
        tagObjTuple *t2 = CilToObj(file, g_10016770, 0);
        fclose(file);
        unsigned char byte = 0xf;
        IfilePutNbytes(&byte, 1, 0);
        ++t2->field_18;
        opt = g_103e7760.whole;
    }
    if (opt & 0x10) {
        file = il_file((unsigned)pchName, g_100163bc);
        CilToObj(file, g_10017728, pool);
        fclose(file);
        ModReleasePchs();
        free(pchName);
    }
}
