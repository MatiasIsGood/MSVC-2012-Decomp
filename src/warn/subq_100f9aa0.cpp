// warn.obj: EmitUninitWarnings - walk a function's tuples and warn about possibly uninitialized uses.
struct tagBV {
    unsigned field_0;
    unsigned char field_4;
};
struct tagSYM {
    char field_0[0x38];
    unsigned key;         // 0x38
};
struct Tuple_u {
    char field_0[0xc];
    unsigned char kind;   // 0xc
    char field_d[3];
    char field_10[0x14];
    tagSYM *sym;          // 0x24
    char field_28[0x10];
};
struct tagFUNC {
    char field_0[8];
    void *blocks;         // 8
};

tagBV *__fastcall BvAllocPbv(int);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
int __fastcall SbvTestBit(tagBV *, unsigned);
void __fastcall SbvSetBit(tagBV *, unsigned);
extern __declspec(thread) int tls_dce0;
void __fastcall WalkBlockAndEmit4700(void *, void *);
int __fastcall WillEmitWarning(int, int);
void __fastcall Emit4701_or_4703(void *, void *);

// @ 0x100f9aa0 open 39% partial: only the block/tuple walk skeleton is reconstructed (BvAllocPbv pair, SbvAnd/SbvMinus liveness, SbvTestBit/SbvSetBit on the symbol chains, WalkBlockAndEmit4700 and the WillEmitWarning/Emit4701_or_4703 tail); the 0x20-byte frame and most block conditions are not
void __fastcall EmitUninitWarnings(tagFUNC *func, tagBV *bv, unsigned long a, int b)
{
    tagBV *used = BvAllocPbv(8);
    used->field_4 = 8;
    tagBV *defs = BvAllocPbv(8);
    defs->field_4 = 8;
    for (void *block = *(void **)func->blocks; block; block = *(void **)block) {
        if (((unsigned char *)block)[0x18] & 1) {
            void *tuple = *(void **)((char *)block + 0x1c);
            tagBV *live = *(tagBV **)((char *)tuple + 4);
            SbvAnd(bv, live);
            SbvMinus(bv, used);
            SbvMinus(live, defs);
            if (*(unsigned *)bv == 0) {
                WalkBlockAndEmit4700(func, block);
                continue;
            }
        }
        for (void *t = *(void **)((char *)block + 4); t; t = *(void **)t) {
            if (*(unsigned *)((char *)t + 8) == 0x50d || *(unsigned *)((char *)t + 8) == 0x52b) {
                if (WillEmitWarning(4, 0x2bd) || WillEmitWarning(4, 0x2bf) || *(int *)&tls_dce0 != 0)
                    Emit4701_or_4703(t, bv);
            }
        }
    }
}



