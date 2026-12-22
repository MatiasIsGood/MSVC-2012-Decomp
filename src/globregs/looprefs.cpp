// Symbols referred to by a loop, collected into a bit vector per loop (globregs.obj).
struct tagBV;
struct tagLOOP;

enum tagMEMPOOL { MEMPOOL_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvSetAll(tagBV *bv, unsigned long n);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
int __fastcall LoopSharesExits(tagLOOP *loop);
int __fastcall LoopTailsBadFlow(tagLOOP *loop);

struct tagBV {
    int field_0;
    unsigned char field_4;
    char pad_5[0x2b];
};

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
extern __declspec(thread) tagLOOP *tls_df24;

struct SymInfo {
    unsigned long bit;
};
struct Sym {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0x2f];
    SymInfo *info;
};
struct Tup {
    void *vtable;
    Tup *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[0x16];
    Sym *sym;
    Sym *other;
    char pad_2c[4];
    Tup *src;
    Tup *dst;
};
struct LoopBlock {
    char pad_0[0x1c];
    Tup *first;
    Tup *end;
    char pad_24[0x10];
    tagBV *field_34;
    char pad_38[0x10];
    tagBV *field_48;
    tagBV *field_4c;
};
struct LoopTail {
    LoopBlock *block;
    LoopTail *next;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;
    char pad_8[0xc];
    LoopBlock *last;
    LoopBlock *first;
    char pad_1c[8];
    LoopTail *tails;
    char pad_28[8];
    tagLOOP *pending;
    char pad_34[4];
    tagBV *referred;
    char pad_3c[0x10];
    unsigned char flags;
};

// @ 0x1016ae80 open 83% frame: aligned frame, common-vector spill and cold tuple checks
void __fastcall InitLoopRefdSyms(tagLOOP *loop, unsigned long bvnum)
{
    tagBV *common = BvAllocPbv(MEMPOOL_9);
    common->field_4 = 9;
    for (; loop; loop = loop->next) {
        tagBV *bv = BvAllocPbv(MEMPOOL_9);
        bv->field_4 = 9;
        loop->referred = bv;
        SbvSetAll(bv, bvnum);
        if (!(loop->flags & 1) && !LoopSharesExits(loop) && !LoopTailsBadFlow(loop)) {
            SbvCopy(common, loop->last->field_48);
            for (LoopTail *tail = loop->tails; tail; tail = tail->next)
                SbvAnd(common, tail->block->field_4c);
            SbvMinus(bv, common);

            LoopBlock *last = loop->last;
            if (last != loop->first) {
                Tup *end = last->end;
                Tup *it;
                for (it = last->first; it != last->end; it = it->next) {
                    if ((it->flags & 1) && it->dst && it->dst->kind == 6 && it->dst->opcode == 0x4fe) {
                        Tup *src = it->dst->src;
                        if (src->other && src->other->kind == 2) {
                            unsigned long bit = src->sym->info->bit;
                            if (SbvTestBit(last->field_34, bit) && SbvTestBit(last->field_48, bit))
                                break;
                        }
                    }
                }
                if (it != end) {
                    loop->pending = tls_df24;
                    tls_df24 = loop;
                }
            }
        }
        InitLoopRefdSyms(loop->inner, bvnum);
    }
    SbvFree(common);
}
