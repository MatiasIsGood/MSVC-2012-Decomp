// mdmisc.obj: does one parameter's home location appear more than once?
#include "tuple.h"

struct tagSYM;
struct tagREGION;
struct tagFUNC;

struct RegionList {
    tagREGION *region;
    RegionList *next;
};

struct tagREGION {
    int field_0;
    int kind;                               // 0x04
    char field_8[0x40];
    tagFUNC *funclet;                       // 0x48
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[4];
    tagSYM *field_4;                        // 0x04
    unsigned char field_8;                  // 0x08
    char field_9[3];
    int field_c;                            // 0x0c  home location id
    char field_10[8];
    int field_18;
    char field_1c[4];
    int field_20;                           // 0x20
    int field_24;
    tagSYM *field_28;
    int field_2c;
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                          // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                    // 0x08
    char field_c[0x24];
    RegionList *regions;                    // 0x30
    char field_34[0x58];
    int paramCount;                         // 0x8c
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

struct MdTls {
    char gap_116b0[0x116b0];
    int field_116b0;                        // 0x116b0
};
struct ThreadState {
    int field_0[2];
    MdTls tls;
};
extern __declspec(thread) ThreadState tls_0;
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);
unsigned long LoMoveOpcode(TupleType type);

static __forceinline int KeepMask(int value, int mask)
{
    int masked = value & mask;
    if (!masked)
        return 0;
    return masked;
}

// @ 0x1008fc00 open 77% layout: profile block order plus c2 tail-merging the return epilogues here (original keeps four separate ret sequences); registers differ
int __fastcall MdmUsesOneParamHomeLocation(tagFUNC *func, tagSYM *sym, int paramIndex)
{
    if (tls_0.tls.field_116b0 && paramIndex < func->paramCount)
        return 1;
    tagSYMLIST *overlay = StkGetOverlayedSyms(sym);
    if (!overlay && paramIndex >= func->paramCount)
        return 0;
    int home = sym->field_c;
    for (RegionList *r = func->regions; r; r = r->next) {
        tagREGION *region = r->region;
        tagFUNC *f;
        if (region->kind == 2)
            f = func;
        else if (region->kind == 7 || region->kind == 8 || region->kind == 5 || region->kind == 6) {
            f = region->funclet;
            if (!f)
                continue;
        } else
            continue;
        for (Tuple *marker = f->graph->first->marker; marker; marker = marker->next) {
            if (!(marker->flags & 1))
                continue;
            int phase = 0;
            for (Tuple *op = marker->src;; op = op->next) {
                if (!op) {
                    if (phase++)
                        break;
                    op = marker->dst;
                    if (!op)
                        break;
                }
                tagSYM *s;
                if (op->kind == 3)
                    s = op->sym;
                else if (KeepMask(1 << op->kind, 0x60)) {
                    s = op->indirectSym;
                    if (!s)
                        continue;
                } else if (op->kind == 2)
                    s = op->sym;
                else
                    continue;
                int id = s->field_c;
                if (id == home)
                    return 1;
                for (tagSYMLIST *e = overlay; e; e = e->next)
                    if (e->sym->field_c == id)
                        return 1;
            }
        }
    }
    Tuple *entry = func->graph->first->marker;
    for (Tuple *t = entry; t; t = t->next) {
        if (t->opcode == 0x595)
            return 0;
        if (!(t->flags & 1))
            continue;
        for (Tuple *p = t->dst; p; p = p->next) {
            if (p->kind != 6)
                continue;
            Tuple *s = p->src;
            if (!s || s->kind != 1)
                continue;
            if (s->reg->field_20 != 5)
                continue;
            if (p->dst || p->field_2c)
                continue;
            if (p->field_38 != paramIndex * 8 + 8)
                continue;
            Tuple *q = Tuple::FindNext(entry, 0x16);
            if (q && (q->opcode == 0x595 || q->opcode == 0x596) && t->opcode == LoMoveOpcode(p->type)) {
                Tuple::Remove(t, 0);
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
