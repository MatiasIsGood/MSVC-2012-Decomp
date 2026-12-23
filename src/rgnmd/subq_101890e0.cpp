// rgnmd.obj: drops the funclet labels that have no region left and rewrites
// the register operand of a label's source as a physical register.

#include "tuple.h"

#pragma pack(push, 1)
struct tagSYM {
    char field_0[8];
    unsigned char field_8;
    char field_9[0x17];
    int field_20;
    char field_24[0x1b];
    int field_3f;
    char field_43[4];
    unsigned short labelFlags;
};
#pragma pack(pop)

struct RegionList {
    struct tagREGION *region;
    RegionList *next;
};

struct tagREGION {
    int field_0;
    int kind;
    int field_8;
    RegionList *children;
    struct tagREGION *parent;
    char field_14[0x10];
    int handlerKind;
    char field_28[0x20];
    struct tagFUNC *funclet;
    char field_4c[0x10];
    Tuple *start;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
    Tuple *last;
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0x20];
    tagREGION *region;
    char field_30[0x18];
    int field_48;
};

struct RgnState {
    char field_0[0x48];
    int field_48;
};

struct RgnTls {
    char field_0[0xdcc4];
    RgnState *field_dcc4;
};

struct ThreadState {
    int field_0[2];
    RgnTls rgn;
};

extern __declspec(thread) ThreadState tls_0;

static __forceinline int KeepMask(int value, int mask)
{
    int masked = value & mask;
    if (!masked)
        return 0;
    return masked;
}

// @ 0x101890e0 open 88% layout: profile block order (line body and label block are cold in the original) plus register picks; body/region/switch code is the same
void __fastcall RgnMdCleanFunclets(tagFUNC *func)
{
    RgnTls *state = &tls_0.rgn;
    func->field_48 = state->field_dcc4->field_48;
    Tuple *end = func->graph->last->last;
    Tuple *t = func->graph->first->marker->next;
    int first = 1;
    while (t != end) {
        Tuple *next = t->next;
        if (KeepMask(1 << t->kind, 0xaffff000)) {
            unsigned short line = t->line;
            if (line) {
                if (first) {
                    if (func->region->kind == 8 || func->region->kind == 5)
                        Tuple::FindNext(func->graph->first->marker, 0x17)->line = line;
                }
                first = 0;
            }
        }
        if (t->opcode == 0x574) {
            Tuple *src = t->src;
            Tuple::UnlinkSrc(t, src);
            unsigned code;
            switch ((unsigned short)src->type.bits & 0xfff) {
            case 1:
                code = 0x31;
                break;
            case 2:
                code = 0x21;
                break;
            case 4:
                code = 0x11;
                break;
            default:
                code = 1;
                break;
            }
            if (src->kind == 1 && src->reg && src->reg->field_8 == 1 && src->reg->field_20 == code)
                continue;
            Tuple *phys = Tuple::MakePhysReg(code, src->type);
            Tuple *op = Tuple::MakeUnary(0x13b, src->type, src, phys, Tuple::InsertAfter, t);
            op->line = t->line;
            Tuple::Remove(t, 0);
            t = op;
        }
        if (t->kind == 0x1a) {
            tagSYM *sym = t->indirectSym;
            if (KeepMask(sym->labelFlags, 1) && func->region->kind == 7 && sym->field_3f == 0)
                Tuple::RemoveLabel(t);
        }
        t = next;
    }
}
