// PpSsaCmp (ssapeepscommon.obj): compares the two source operands of a tuple and merges
// the definitions behind them when their sign/zero extensions agree.
#include "ssa.h"

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    void *list;                     // 0x08
};

struct RegExtra {
    char pad[0xc];                  // 0x00
    RegExtra *field_c;              // 0x0c
    char pad2[0x10];                // 0x10
    unsigned number;                // 0x20
};

struct SsaUse {
    Tuple *sym;                     // 0x00
    Tuple *use;                     // 0x04
};

extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) char *tls_113f4;
extern int tls_index;
extern const unsigned long RegAttrib[];

Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
unsigned char __fastcall CCPTupCondcode(Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
Tuple *__fastcall RegGetSubReg(Tuple *, Tuple *, int, int);
int __fastcall RegGetSubRegIfCan(Tuple *, unsigned long, int);
unsigned __fastcall MapOpcode(unsigned);
void __cdecl Init(unsigned short *, int, int, int);
__int64 __cdecl FixIval(int, int, unsigned short);

// @ 0x1007ec40 open 57% inline: whole body reconstructed from the listing (src1/src2 validation against PpSsaFindDef, opcode groups 0x15b-0x15d / 0x160-0x161, PpSsaDefInRange, dst defUses + CCPTupCondcode, Init/FixIval on the src2 ival, type stores, PpSsaTupReplaceSrc/PpSsaTupRemove), but the original's def-interplay and rewrite blocks (0xef21.., the two RegGetSubReg/MapOpcode cold tails) are only approximated and c2 tail-merges my two operand validations
int __fastcall PpSsaCmp(Tuple *t, Tuple **p)
{
    Tuple *src1 = t->src;
    Tuple *src2 = src1->next;
    unsigned char kind = src1->kind;
    Tuple *def1 = 0, *def2 = 0, *def;
    unsigned flag = 0;
    int one = 1;
    unsigned type = 0;

    *p = 0;
    def = 0;
    if (kind != 7) {
        if (kind != 1)
            return 0;
        if (!src1->reg || src1->reg->kind != kind)
            return 0;
        def1 = PpSsaFindDef(src1, &def);
        if (!def1)
            return 0;
        if (def1->field_2c != t->field_2c)
            return 0;
        if (tls_114cc[def->field_14 >> 2].count != (unsigned)one)
            return 0;
        if (def1->opcode >= 0x15b && def1->opcode <= 0x15d)
            flag = 0;
        else if (def1->opcode >= 0x160 && def1->opcode <= 0x161)
            flag = 1;
        else
            return 0;
    }
    if (src2->kind != 7) {
        if (src2->kind != kind)
            return 0;
        if (!src2->reg || src2->reg->kind != kind)
            return 0;
        def2 = PpSsaFindDef(src2, &def);
        if (!def2)
            return 0;
        if (def2->field_2c != t->field_2c)
            return 0;
        if (tls_114cc[def->field_14 >> 2].count != (unsigned)one)
            return 0;
        if (def2->opcode >= 0x15b && def2->opcode <= 0x15d) {
            if (PpSsaDefInRange(def2->next, t->prev, def2->src))
                return 0;
            type = def2->src->type;
        } else if (def2->opcode >= 0x160 && def2->opcode <= 0x161) {
            flag = 1;
        } else {
            return 0;
        }
    }

    def = 0;
    if (def1) {
        if (def2) {
            if (def1->opcode != def2->opcode)
                return 0;
            Tuple *d1 = def1->src;
            Tuple *d2 = def2->src;
            if (((d1->type ^ d2->type) & 0xfff) != 0)
                return 0;
            type = d2->type;
        } else {
            if (PpSsaDefInRange(def1->next, t->prev, def1->src))
                return 0;
            type = def1->src->type;
        }
    } else if (def2) {
        if (PpSsaDefInRange(def2->next, t->prev, def2->src))
            return 0;
        type = def2->src->type;
    } else {
        return 0;
    }

    if ((type & 0xfff) > (t->type & 0xfff))
        return 0;

    Tuple *dst = t->dst;
    unsigned defNo = dst->field_14 >> 2;
    if (defNo && tls_114cc[defNo].count == 1) {
        SsaUse *use = (SsaUse *)tls_114cc[defNo].list;
        unsigned char cc = CCPTupCondcode(use->use);
        if (!cc)
            return 0;
        if (cc > 2 && cc <= 6)
            flag = 0;
        else if (cc > 6 && cc <= 0xa) {
            if (!flag)
                return 0;
        } else if (cc > 0xa)
            return 0;
    }

    if (src1->kind != 7 && src2->kind == 7) {
        unsigned short ty;
        unsigned lo = src2->field_28;
        unsigned hi = src2->field_2c;
        int pass = (flag != 0) ? 2 : 1;
        Init(&ty, pass, type & 0xfff, 0xfff);
        __int64 fixed = FixIval(lo, hi, ty);
        if ((int)fixed != (int)lo || (int)(fixed >> 32) != (int)hi)
            return 0;
    }

    t->type = (unsigned short)type;
    src1->type = (unsigned short)type;
    src2->type = (unsigned short)type;
    if (def1) {
        PpSsaTupReplaceSrc(t, def1->src, 0);
        PpSsaTupRemove(def1);
    }
    if (def2) {
        PpSsaTupReplaceSrc(t, def2->src, 0);
        PpSsaTupRemove(def2);
    }
    {
        __int64 v = FixIval(src2->field_28, src2->field_2c, (unsigned short)type);
        src2->field_28 = (int)v;
        src2->field_2c = (int)(v >> 32);
    }
    *p = t;
    return 1;
}







