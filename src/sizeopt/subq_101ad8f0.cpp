// sizeopt.obj: SzoReplace - replace a tuple operand by an equivalent one, shrinking it if needed.
#include "fleet/tuple_s032.h"

typedef Tuple *(*SzoReplFn)(Tuple *, Tuple *, Tuple *);

struct tagSYM {
    char field_0[9];
    unsigned char flags_9;   // 9
    char field_a[2];
    int kind;                // 0xc
    char field_10[8];
    int field_18;            // 0x18
    char field_1c[8];
    int field_24;            // 0x24
    int offset;              // 0x28
};

struct tagMOD {
    char field_0[0x398];
    unsigned field_398;
};
extern __declspec(thread) tagMOD *tls_848;

extern TupleType g_103e7xxx;
bool __fastcall sub_100cce90(TupleType &, TupleType &);   // EquivType
void __fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
int __fastcall SmdCanResizeReg(tagSYM *, int);
Tuple *__fastcall SzoMakeRetypeLeaf(Tuple *, TupleType, int);
int __fastcall SmdShortenReplace(Tuple *, int);
void __fastcall SzoResizeInstr(Tuple *, unsigned);
Tuple *__fastcall FindDstSym(Tuple *, Tuple *);

// @ 0x101ad8f0 open 32% partial: only the entry skeleton is reconstructed (the EquivType loop with ReplaceDst,
// the recycle-independent early path, the kind-1 offset setup, the module flag gate, SmdCanResizeReg and
// SzoMakeRetypeLeaf); the 371-byte cold area (kind switch, FindDstSym, SmdShortenReplace/SzoResizeInstr) is not.
int __fastcall SzoReplace(Tuple *instr, Tuple *old, Tuple *nw, Tuple *(__fastcall *fn)(Tuple *, Tuple *, Tuple *))
{
    TupleType oty = old->type;
    TupleType nty = nw->type;
    int oOff = 0, nOff = 0;

    for (;;) {
        if (sub_100cce90(nty, oty)) {
            ReplaceDst(instr, nw, old);
            return 1;
        }
        if (nw->kind == 1)
            nOff = ((tagSYM *)nw->field_24)->offset;
        if (old->kind == 1)
            oOff = ((tagSYM *)old->field_24)->offset;
        if (old->kind != 1)
            break;
        if (!((1 << old->kind) & 6))
            break;
        if (((tagSYM *)old->field_24)->field_18 != 0)
            break;
        if (tls_848->field_398 & 0x78000000)
            break;
        if (!SmdCanResizeReg((tagSYM *)old->field_24, nOff))
            return 0;
        old = SzoMakeRetypeLeaf(old, nty, oOff);
        oty = old->type;
    }
    return 0;
}




