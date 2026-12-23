// @ 0x10184170 open 68% frame: the original aligns the frame (`and esp,-8`) and splits 349 bytes cold; ours has no aligned frame and is missing several 2012-only blocks
// WvmLoIndirAddr: lower the address part of an indirection (lowerw.obj).
// Adapted from the 2005 source (MSVC-2005-Decomp/c2/lowerw.c:2003) with the 2012
// intrinsic numbers read off the listing.
#include "tuple.h"

struct tagFUNC;
struct tagSYM {
    TupleType type;        // 0
    int field_4;
    int field_8a;
    unsigned char kind;    // 8
    char field_9[3];
    tagSYM *alias;         // 0xc
    tagSYM *equivNext;     // 0x10
    char field_14[4];
    void *def;             // 0x18
    char field_1c[4];
    unsigned key;          // 0x20
};

extern TupleType g_103f99c4, g_103fa118;
int __fastcall WvmSymRequiresIndir(tagSYM *sym);
void __fastcall WvmLoOperand(tagFUNC *f, Tuple *t);
void __fastcall WvmLoIntrin(tagFUNC *f, Tuple *def);
void __fastcall WvmLoLoadSym(Tuple *t);
void __fastcall WvmLoIntConst(Tuple *t);
Tuple *__fastcall WvmMakeInstr(unsigned long op, TupleType type);
Tuple *__fastcall WvmMakeUnary(unsigned long op, Tuple *inner, TupleType type);
void __fastcall ChangeLeafType(Tuple *leaf, TupleType type);
void __fastcall ChangeToExtract(Tuple *t);

unsigned char __fastcall WvmLoIndirAddr(tagFUNC *f, Tuple *ind, int noFold)
{
    unsigned char align = (unsigned char)ind->field_3c;
    Tuple *base = ind->src;

    if (base) {
        if ((1u << base->kind) & 0x140000) {
            Tuple *def = (Tuple *)base->sym->def;
            if (def && def->kind == 0x12) {
                unsigned n = def->intrinNum;
                if (n == 0xba5) {
                    Tuple *obj = (Tuple *)((Tuple *)((Tuple *)def->src)->sym->def)->src;
                    if (noFold == 0) {
                        if (obj->kind == 4 && obj->sym->kind != 3 && obj->sym->kind != 4
                            && obj->sym->kind != 5 && obj->sym->kind != 6
                            && WvmSymRequiresIndir(obj->sym) == 0) {
                            obj->kind = 2;
                            ChangeLeafType(obj, obj->type);
                            WvmLoLoadSym(obj);
                            return align;
                        }
                        if (((1u << obj->kind) & 0x140000) && obj->sym->def != 0
                            && ((Tuple *)obj->sym->def)->kind == 0x12
                            && ((Tuple *)obj->sym->def)->intrinNum == 0xba6) {
                            Tuple *d2 = (Tuple *)obj->sym->def;
                            Tuple *inner = (Tuple *)((Tuple *)((Tuple *)d2->src)->next->sym->def)->src;
                            WvmLoOperand(f, (Tuple *)((Tuple *)d2->src)->sym->def);
                            if (((Tuple *)d2->src)->flags & 0x40)
                                WvmMakeInstr(0x404, g_103f99c4);
                            WvmMakeUnary(0x691, inner, d2->type);
                            return align;
                        }
                    }
                    WvmLoOperand(f, obj);
                    return align;
                }
                if (n == 0xba6 || n == 0x21e || n == 0x608 || n == 0xbad) {
                    WvmLoIntrin(f, def);
                    return align;
                }
                if (n == 0xba7) {
                    WvmLoOperand(f, (Tuple *)((Tuple *)((Tuple *)def->src)->sym->def)->src);
                    WvmLoOperand(f, (Tuple *)((Tuple *)((Tuple *)((Tuple *)def->src)->next)->sym->def)->src);
                    return align;
                }
            }
        }
        WvmLoOperand(f, base);
    }
    if (ind->dst) {
        WvmLoOperand(f, ind->dst);
        if (ind->src)
            WvmMakeInstr(0x368, ind->src->type);
    }
    if (ind->field_38 || (!ind->src && !ind->dst)) {
        WvmLoIntConst(Tuple::MakeIntConst(g_103fa118, (int)ind->field_40));
        TupleType aty;
        if (!ind->src) {
            if (!ind->dst)
                return align;
            aty = ind->dst->type;
        } else {
            aty = ind->src->type;
        }
        WvmMakeInstr(0x368, aty);
    }
    return align;
}
