// Assignment node of the reader: stores a value into the top stack tuple
// (reader.obj).
#include "reader.h"

struct tagNODE {
    int field_0;
    unsigned ty;            // 0x04
    char field_8[2];
    unsigned short f06;     // 0x0a
    char field_c[4];
    int f08;                // 0x10
    char field_14[0x14];
    int f28;                // 0x28
};

struct tagSSR {
    char field_0[0x34];
    unsigned char cls;      // 0x34
};


extern int g_103ea4cc;
extern int Wvm_flag;
extern int g_10d40c38;

Tuple *RdrTopStackDst(tagTUPSTACK *);
void *getmem(int, unsigned);
Tuple *MakeTmpMbUnary(unsigned, TupleType, Tuple *, Tuple *, void *, Tuple *);
Tuple *MakeMbUnary(unsigned, TupleType, Tuple *, Tuple *, Tuple *, void *, Tuple *);
Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void *, Tuple *);
void RdrMemcpy(tagTUPSTACK **, tagNODE *);
void RdrExtract(tagTUPSTACK *, unsigned, int, int, int);
void RdrTopStackMerge(tagTUPSTACK **, Tuple **, Tuple **, int);
void RdrBitAssign(tagTUPSTACK **, tagNODE *);
void RdrAddCvts(Tuple *, unsigned, Tuple **);
void RdrAppendTuple(tagTUPSTACK *, Tuple *);
void RdrHoistMbAssign(tagTUPSTACK **);
int CgiIntrinProducesFlow(int);

// @ 0x100a6be0 open 18% partial: top-of-stack dest, stack swap and the assign tail only; the TYC_BLOCK memcpy path and the callback paths are not reconstructed
void __fastcall RdrAssign(tagTUPSTACK **pstk, tagNODE *n)
{
    tagTUPSTACK *s = *pstk;
    Tuple *dst;
    unsigned cls = (n->ty >> 12) & 0x1f;

    if ((cls == 6 || cls == 7) && (g_10d40c38 = n->f08, (unsigned)g_10d40c38 >= 0x1000)) {
        if (Wvm_flag == 0 || s->top == 0 || s->top->kind != 0x11) {
            RdrMemcpy(pstk, n);
            (*pstk)->field_c &= ~0x40;
            return;
        }
        g_10d40c38 = 0;
    }
    dst = RdrTopStackDst(s);
    if (dst->kind == 6 && (cls == 6 || cls == 7)) {
        Tuple *sz = (Tuple *)getmem(0, 0x20);
        sz->opcode = 0x1b7;
        sz->type.bits = 0x1004;
        sz->field_24 = (Tuple *)g_10d40c38;
        s->top = (Tuple *)MakeTmpMbUnary(0x29d, dst->type, dst, sz, 0, s->top);
    } else {
        RdrAppendTuple(s, dst);
    }
    {
        tagTUPSTACK *top = *pstk;
        tagTUPSTACK *nxt = top->next;
        *pstk = nxt;
        top->next = nxt->next;
        nxt->next = top;
    }
    if ((*pstk)->field_c & 4) {
        RdrBitAssign(pstk, n);
        (*pstk)->field_c &= ~0x40;
        return;
    }
    RdrExtract(*pstk, n->ty, n->f08, n->f06, n->f28);
    {
        Tuple *a;
        Tuple *b;
        RdrTopStackMerge(pstk, &a, &b, 0);
        if (cls != 6 && cls != 7) {
            RdrAddCvts(a, n->ty, &s->top);
            s->top = (Tuple *)MakeUnary(0x510, a->type, a, b, 0, s->top);
        } else {
            Tuple *sz = (Tuple *)getmem(0, 0x20);
            sz->opcode = 0x1b7;
            sz->type.bits = 0x1004;
            sz->field_24 = (Tuple *)g_10d40c38;
            s->top = (Tuple *)MakeMbUnary(0x29e, a->type, a, b, sz, 0, s->top);
            if (CgiIntrinProducesFlow(0xac)) {
                RdrHoistMbAssign(pstk);
                (*pstk)->field_c &= ~0x40;
                return;
            }
        }
    }
    (*pstk)->field_c &= ~0x40;
}




