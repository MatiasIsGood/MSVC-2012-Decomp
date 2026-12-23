// Turns a call followed by "return" into a jump, when the call's result goes straight to the return.

struct tagMOD {
    char field_0[0x394];
    unsigned flags_394;                             // 0x394
};

class Tuple {
public:
    void *vtable;                                   // 0
    Tuple *next;                                    // 4
    int opcode;                                     // 8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    char pad_e[2];
    unsigned type;                                  // 0x10
    char pad_14[4];
    Tuple *field_18;                                // 0x18
    unsigned short field_20;                        // 0x20
    char pad_22[2];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char pad_38[0xc];
    int field_44;                                   // 0x44
    int field_48;                                   // 0x48
};

struct tagFUNC {
    char pad_4[4];
    Tuple *field_8;                                 // 8
    char pad_c[0x48 - 0xc];
    int field_48;                                   // 0x48
    char pad_4c[0xe4 - 0x4c];
    unsigned field_e4;                              // 0xe4
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;
extern int DebugCallSiteInfo;
extern unsigned char RegAttrib[];
extern unsigned short SymExtractOpcode[];
extern int LoCheckCallRetToJmp(Tuple *t, int *a, int *b);
extern Tuple *MakePhysReg(unsigned long, unsigned);
extern Tuple *MakeUnary(unsigned long, unsigned, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
extern Tuple *ReplaceSrc(Tuple *, Tuple *);
extern Tuple *FindNext(Tuple *, unsigned char);
extern Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
extern Tuple *UnlinkSrc(Tuple *, Tuple *, Tuple *);
extern void MscCollectRegsKilledByTailcall(tagFUNC *, Tuple *);
extern void TransferSrcs(Tuple *, Tuple *);
extern int HasVolatile(Tuple *);
extern void Remove(Tuple *);
extern void InsertBefore(Tuple *, Tuple *);
extern Tuple *Copy(Tuple *, int);
extern int csize(Tuple *);
extern int StackHasOnlyArgumentArea(tagFUNC *);
extern Tuple *GetParameter(int);
extern Tuple *MakeSym(unsigned long, unsigned, int);
extern Tuple *ReplaceDst(Tuple *, Tuple *);
extern int FindSrcRegInterf(Tuple *, Tuple *);
extern int FindDstRegInterf(Tuple *, Tuple *);
extern Tuple *Volatilize(Tuple *, int);
extern Tuple *ArgumentIsSameSlotParameter(Tuple *, Tuple *);

// @ 0x1016cba0 open 29%
bool __fastcall LoFinalTryCallRetToJmp(Tuple *t, tagFUNC *f)
{
    char flag = 0;
    Tuple *p = t->field_18;
    for (; p; p = p->field_18) {
        if (p->opcode == 0x7e || p->opcode == 0x141)
            break;
        if (p->kind == 0x1a) {
            if (*(int *)(p->field_2c + 0x3f) != 0) {
                flag = 1;
                continue;
            }
        } else if (p->kind != 0xe) {
            return false;
        }
        break;
    }
    int a = 0;
    int b = 0;
    if (!LoCheckCallRetToJmp(p, &a, &b))
        return false;
    if ((f->field_e4 >> 0x13) & 1) {
        Tuple *x = (Tuple *)f->field_8->next;
        Tuple *s = x->src;
        for (; s; s = s->next) {
            if (s->kind == 1 && s->field_28) {
                Tuple *r = (Tuple *)s->field_28;
                if (r->kind == 1 && *(int *)(r->field_2c + 0x20) == 3)
                    return false;
            }
        }
    }
    if (flag)
        return false; // guessed: the pogo path at 0x1016ce0b
    int saved = a;
    for (Tuple *s = p->src; s; s = s->next) {
        unsigned char k = s->kind;
        if (k == 1 && s->field_28 != 0) {
            Tuple *r = (Tuple *)s->field_28;
            if (r->kind == k && (RegAttrib[*(int *)(r->field_2c) * 4] & k))
                break;
        }
        if (k == 2)
            break;
        if (k == 6 || k == 5)
            return false;
    }
    Tuple *src = p->src;
    if (src) {
        unsigned type = *(unsigned *)((char *)src + 0x10);
        Tuple *reg = MakePhysReg(1, type);
        MakeUnary(0x13b, *(unsigned *)((char *)src + 0x10), reg, src, InsertBefore, p);
        ReplaceSrc(p, reg);
    }
    FindNext(*(Tuple **)((char *)*(void **)f->field_8 + 0x1c), 0x17);
    int size = 0x20;
    int limit = 8;
    if (size >= p->field_48) {
        if (0x20 < p->field_48) {
            // cold 0x1016ceb4: the alignment / argument-area path
            tagFUNC *func = f;
            size = 0;
            for (Tuple *q = p->next; q != (Tuple *)saved; q = q->next)
                if (q->flags & 1)
                    size += csize(q);
            if (StackHasOnlyArgumentArea(func))
                size -= 4;
            void *tls = ((void **)__readfsdword(0x2c))[tls_index];
            if (*(int *)((char *)tls + 8 + 0xdd00) == 0) {
                if (size > 0)
                    return false;
            } else if (size > 7) {
                return false;
            }
            for (Tuple *q = p->next; q; q = q->next) {
                if (q->kind == 0x1a)
                    break;
                Tuple *c = Copy(q, 0);
                InsertBefore(q, c);
                if (q->kind == 0xf) {
                    saved = (int)c;
                    break;
                }
            }
            return false; // placeholder for the loop back into the main flow
        }
    }
    // main path: make the branch
    unsigned branchOp = 0x103 + (p->src->kind != 4);
    void *tls = ((void **)__readfsdword(0x2c))[tls_index];
    *(unsigned short *)((char *)tls + 0xdcbc) = p->field_20;
    Tuple *value;
    if (p->field_20 == 0)
        value = UnlinkSrc(p, p->src, 0);
    else
        value = 0;
    (void)value;
    return true;
}
