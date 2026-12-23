// build: ltcg /GS
// PtInlUpdateEntryParamList: rebuild the entry block's parameter list of a
// partially inlined function (drop, replace and add formals) and return the
// selector tuple for the parameter switch.

struct tagSYM;
struct tagSSR;
struct tagBV;
struct SBVITER { unsigned key; char words[8]; };
class Tuple;
class TupleType { public: unsigned bits; };

struct tagSSR {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[4];
    unsigned key;                   // 0x28
    char field_2c[0x13];
    unsigned char field_3f;         // 0x3f
};

struct tagSYM {
    char field_0[4];
    tagSSR *ssr;                    // 0x04
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    tagSYM *equivNext;              // 0x10
    unsigned typeBits;              // 0x14
    int size;                       // 0x18
    char field_1c[4];
    unsigned key;                   // 0x20
    char field_24[4];
    int offset;                     // 0x28
    unsigned field_2c;              // 0x2c
    unsigned char alignCode;        // 0x30
    char field_31[3];
    tagSYM *field_34;               // 0x34
    char field_38[7];
    unsigned char field_3f;         // 0x3f
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    unsigned typeBits;              // 0x10
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    unsigned field_1c;              // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { unsigned field_24; tagSYM *sym; };  // 0x24
    int size;                   // 0x28
    unsigned field_2c;              // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned field_38;              // 0x38
    unsigned field_3c;              // 0x3c
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    char field_8[0x14];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

struct tagFUNC {
    char field_0[4];
    void *retSym;                   // 0x04
    tagFLOWGRAPH *graph;            // 0x08
};

struct tagBV;
extern int SymExtractOpcode[];
extern TupleType g_103ea4a0;

tagSYM *__fastcall SSGetBESym(void *retSym);
int __fastcall SbvTestAndClrBit(unsigned bit, tagBV *bv);
int __fastcall SbvTestBit(tagBV *bv, unsigned bit);
int __fastcall SbvNextEx(tagBV *bv, void *it);
tagSYM *__fastcall SymKeyToSym(unsigned key);
Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
Tuple *__fastcall FindPrev(Tuple *t, unsigned char kind);
tagSYM *__fastcall newname(unsigned short type, int a, int b, int c, int d);
tagSYM *__fastcall SymMakeUserVar(tagSYM *sym);
tagSYM *__fastcall MakeUserVar(int type, int size, unsigned align);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, unsigned type, int size, int offset);
Tuple *__fastcall MakeSym(unsigned long op, unsigned type, tagSYM *sym);
void __fastcall SbvSetBit(unsigned bit, tagBV *bv);
void __fastcall Free(Tuple *t);
char *__fastcall getmem(unsigned pool, unsigned size);
unsigned __fastcall iltype(unsigned type);
extern "C" void *__cdecl _alloca(unsigned size);

// @ 0x1017ec90 open 80% regalloc: the frame is 0x28 against 0x30 and the spill/register choices of the formals and sorted-symbol loops differ; the profile block order differs too
Tuple *__fastcall PtInlUpdateEntryParamList(tagFUNC *f, Tuple *entryT, tagBV *a,
                                            tagBV *b, tagBV *c, unsigned long mask)
{
    Tuple *fm, *prev, *next, *sel, *begin, *endMark;
    unsigned n = 0, i, k;
    tagSSR **saved;
    tagSYM *sortedHead, *s;

    if (f->retSym != 0) {
        tagSYM *rs = SSGetBESym(f->retSym);
        if (SbvTestAndClrBit(rs->key, a) == 0) {
            // the return slot becomes an auto
            tagSYM *m = rs->base;
            while (m != 0) {
                m->kind = 4;
                m = m->equivNext;
            }
            rs->ssr->field_3f = (rs->ssr->field_3f & 0xf3) | 2;
            f->retSym = 0;
        }
    }

    for (fm = (Tuple *)entryT->field_2c; fm != 0; fm = fm->next)
        n++;
    saved = (tagSSR **)_alloca((n + 1) * sizeof(tagSSR *));
    for (i = 0, fm = (Tuple *)entryT->field_2c; fm != 0; fm = fm->next)
        saved[i++] = fm->sym->base->ssr;

    prev = 0;
    for (begin = f->graph->first->first->next; begin != 0; begin = begin->next)
        if (begin->kind == 0x16 && begin->opcode == 0x598)
            break;
    endMark = 0;
    if (begin != 0) {
        for (endMark = f->graph->last->end->prev; endMark != 0; endMark = endMark->prev)
            if (endMark->kind == 0x16 && endMark->opcode == 0x599)
                break;
    }
    for (fm = (Tuple *)entryT->field_2c; fm != 0; fm = next) {
        tagSYM *sym = fm->sym;
        next = fm->next;
        if (SbvTestAndClrBit(sym->key, a) == 0) {
            tagSSR *ssr = sym->base->ssr;
            tagSYM *m = sym->base;
            while (m != 0) {
                m->kind = 4;
                m = m->equivNext;
            }
            ssr->field_3f = (ssr->field_3f & 0xf3) | 2;
            if (prev == 0)
                entryT->field_2c = (unsigned)next;
            else
                prev->next = next;
            Free(fm);
            if (begin != 0) {
                unsigned *nd = (unsigned *)getmem(0, 8);
                nd[0] = (unsigned)ssr;
                nd[1] = begin->field_1c;
                begin->field_1c = (unsigned)nd;
                endMark->field_1c = (unsigned)nd;
            }
        } else if (SbvTestBit(b, sym->key)) {
            tagSYM *nm = newname((unsigned short)0x1004, 4, 0, 0, 0);
            nm->field_3f |= 1;
            tagSYM *rs = SymMakeUserVar(nm);
            fm->size = 0;
            Free(fm);
            Tuple *nl = MakeSym(SymExtractOpcode[rs->kind], rs->typeBits, rs);
            if (prev == 0)
                entryT->field_2c = (unsigned)nl;
            else
                prev->next = nl;
            nl->field_d[0] |= 0x10;
            nl->next = next;
            prev = nl;
        } else {
            prev = fm;
        }
    }

    sel = 0;
    if (mask >= 2) {
        tagSYM *ss = MakeUserVar(iltype(g_103ea4a0.bits), 4, newname((unsigned short)iltype(g_103ea4a0.bits), 4, 0, 0, 0)->alignCode);
        sel = MakeSym(SymExtractOpcode[ss->kind], ss->typeBits, ss);
        sel->field_d[0] |= 0x10;
        if (prev == 0)
            entryT->field_2c = (unsigned)sel;
        else
            prev->next = sel;
        prev = sel;
    }

    sortedHead = 0;
    void *it = 0;
    for (k = SbvNextEx(a, &it); k != (unsigned)-1; k = SbvNextEx(a, &it)) {
        s = SymKeyToSym(k);
        for (tagSYM *m = s->base; m != 0; m = m->equivNext)
            m->kind = 5;
        s->base->ssr->field_3f = (s->base->ssr->field_3f & 0xf7) | 6;
        s->base->ssr->flags &= 0xfffff7ff;

        tagSYM *pp = 0;
        tagSYM *p;
        for (p = sortedHead; p != 0; pp = p, p = p->field_34) {
            if (s->base->ssr->key < p->base->ssr->key ||
                (s->base == p->base &&
                 s->offset - s->base->offset < p->offset - p->base->offset))
                break;
        }
        s->field_34 = p;
        if (pp == 0)
            sortedHead = s;
        else
            pp->field_34 = s;
    }

    for (s = sortedHead; s != 0; ) {
        tagSYM *nextS = s->field_34;
        tagSYM *rs;
        if (s == s->base) {
            if (SbvTestBit(b, s->key))
                rs = SymMakeUserVar(newname((unsigned short)0x1004, 4, 0, 0, 0)), s->field_34 = rs;
            else
                rs = s;
        } else {
            rs = MakeUserVar(iltype(s->typeBits), s->size, 0);
            for (tagSYM *m = s->base; m != 0; m = m->equivNext) {
                if (s->offset <= m->offset && m->offset + m->size <= s->offset + s->size) {
                    SbvSetBit(m->key, c);
                    m->field_34 = SymMakeEquiv(rs, m->typeBits, m->size, m->offset - s->offset);
                }
            }
        }
        Tuple *nl = MakeSym(SymExtractOpcode[rs->kind], rs->typeBits, rs);
        nl->field_d[0] |= 0x10;
        if (prev == 0)
            entryT->field_2c = (unsigned)nl;
        else
            prev->next = nl;
        prev = nl;
        s = nextS;
    }

    for (i = 0; i < n; i++) {
        for (fm = (Tuple *)entryT->field_2c; fm != 0; fm = fm->next)
            if (saved[i] == fm->sym->base->ssr)
                break;
        if (fm == 0)
            saved[i]->field_3f = (saved[i]->field_3f & 0x3f) | 0x40;
    }
    return sel;
}










