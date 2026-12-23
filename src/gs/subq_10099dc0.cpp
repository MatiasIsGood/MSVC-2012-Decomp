// @ 0x10099dc0 open 26% other: no 2005 source exists for this function; only the tuple walk, the TLS line update and a rough dst/src scan with GSOptCheckUseIsSafe/GetParameterNumberFromSym/SbvTestBit/SbvSetBit are reproduced, the int64 offset comparisons and the parameter-word updates are not
// GSOptAnalyzeFunc: checks the uses of the function's parameters for /GS vulnerability and marks the bits.
struct tagPARAMPTRGSINFO;
struct tagBV;
struct tagSYM;
struct tagFUNC;
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned type;                  // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };  // 0x24
    union { int field_28; tagSYM *reg; };        // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct tagFUNC {
    char field_0[4];
    void *symbol;                   // 0x04
    tagBLOCK **blocks;              // 0x08
    char field_c[0x3c];
    int lineBase;                   // 0x48
};
struct tagSYM {
    unsigned type;                  // 0x00
    char field_4[4];
    unsigned char storage;          // 0x08
    unsigned char flags_9;          // 0x09
    unsigned char flags_a;          // 0x0a
    unsigned char flags_b;          // 0x0b
    tagSYM *base;                   // 0x0c
    tagSYM *nextEquiv;              // 0x10
    unsigned field_14;
    void *definition;               // 0x18
    unsigned field_1c;
    unsigned long number;           // 0x20
};
struct tagSYMBOL {
    char field_0[0x18];
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char kind;             // 0x34
    char field_35[6];
    unsigned attributes;            // 0x3b
    unsigned char storage;          // 0x3f
};

extern int tls_index;
extern __declspec(thread) char tls_0[];

Tuple *__fastcall FindNext(Tuple *t, unsigned char opcode);
Tuple *__fastcall FindUse(Tuple *t, Tuple **use);
int __fastcall GSBufferCandidate(tagFUNC *, tagSYMBOL *);
int __fastcall GSOptCheckUseIsSafe(Tuple *t, Tuple *use, tagSYM **pbase, unsigned __int64 *poffset,
                                   unsigned __int64 *pscale, int *pflag);
int __fastcall GSCallArgIsVulnerable(Tuple *call, unsigned index);
int __fastcall GetParameterNumberFromSym(Tuple *t, tagSYM *sym);
int __fastcall SbvTestBit(void *bv, unsigned long bit);
void __fastcall SbvSetBit(void *bv, unsigned long bit);
__int64 __cdecl allmul(__int64, __int64);

bool __fastcall GSOptAnalyzeFunc(tagFUNC *func, int count, tagPARAMPTRGSINFO *const args, tagBV *bv)
{
    int any = 0;
    Tuple *t = FindNext(func->blocks[0]->first, 0x17);
    for (;;) {
        Tuple *instr = t;
        if (!instr)
            break;
        if (instr->flags & 1) {
            *(unsigned short *)(tls_0 + 0xdcbc) = instr->line;
            if (instr->line)
                *(unsigned *)(tls_0 + 0xdcb0) = instr->line + func->lineBase;
            for (Tuple *d = instr->dst; d; d = d->next) {
                if (d->kind == 2) {
                    tagSYM *base = d->reg->base;
                    if (base->definition != 0) {
                        tagSYM *sym = (tagSYM *)base->definition;
                        if (sym->storage == 1 && ((sym->flags_b >> 1) & 7) == 3 &&
                            SbvTestBit(bv, sym->number) == 0) {
                            unsigned __int64 offset = 0, scale = 0;
                            int flag = 1;
                            tagSYM *pbase = 0;
                            int safe = GSOptCheckUseIsSafe(instr, d, &pbase, &offset, &scale, &flag);
                            int number = GetParameterNumberFromSym(instr, pbase);
                            if (safe != 0 && SbvTestBit(bv, number) == 0)
                                any = 1;
                        }
                    }
                }
            }
            for (Tuple *s = instr->src; s; s = s->next) {
                if (s->kind == 3) {
                    tagSYM *sym = s->sym;
                    if (sym != 0 && sym->storage == 1 && ((sym->flags_b >> 1) & 7) == 1) {
                        if (GSBufferCandidate(func, (tagSYMBOL *)sym->base) != 0)
                            any = 1;
                    } else if (sym != 0 && sym->storage == 1 && ((sym->flags_b >> 1) & 7) == 3) {
                        SbvSetBit(bv, sym->number);
                    }
                }
            }
        }
        t = instr->next;
    }
    return any != 0;
}
