// peeps.obj: give an instruction that sets the condition codes its flags-register uses.
// Logic follows the 2005 reference (MSVC-2005-Decomp/c2/peeps.c:62); names are the 2012 ones
// read off this object's listing. The 2012 opcode switch has more arms than the 2005 reference.
#include "tuple.h"

struct tagSYM {
    TupleType type;                                    // 0x00
    char field_4[0x14];
    Tuple *definition;                                 // 0x18
    char field_1c[4];
    unsigned number;                                   // 0x20
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagSYM *tls_113f4;            // the register symbol table
extern const unsigned RegAttrib[];
extern const unsigned TupCCEncode[];
extern const unsigned MdCCToReg[];
extern TupleType g_103fa828;

Tuple *__fastcall FindSrcRegInterf(Tuple *, tagSYM *);
Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
Tuple *__fastcall MakePhysReg(unsigned, TupleType);
void __fastcall AppendDst(Tuple *, Tuple *);
void __fastcall GCSetPtrRefTuple(Tuple *);
Tuple *__fastcall GetListTail(Tuple *);
Tuple *__fastcall GetListTailBeforeVolatilePas(Tuple *);
Tuple *__fastcall GetListTailBeforeAuxiliaries(Tuple *);
void __fastcall AppendSrcMemRefRegs(Tuple *);

// @ 0x10145190 open 21% regalloc: only the 2005 opcode-switch arms are ported, the 2012 switch has many more arms (jump tables g_10145680/g_1014578c/g_101458b4/g_10145984/g_10145a98) whose contents are not visible in the listing
void __fastcall CCSetUse(Tuple *t)
{
    unsigned char cc;
    Tuple *d;
    unsigned op;
    int regno = 0x9e;                                   // the flags register
    int makeReg = 0;

    if ((t->flags & 1) == 0)
        return;
    cc = t->condition & 0x1f;
    if (cc != 0) {
        Tuple *s = FindSrcRegInterf(t, &tls_113f4[0x9e]);
        s->sym = &tls_113f4[TupCCEncode[cc] ? MdCCToReg[TupCCEncode[cc]] : 0];
        return;
    }
    d = FindDstRegInterf(t, &tls_113f4[0x9e]);
    op = t->opcode;
    if (op <= 0x1bd) {
        if (op == 0x1bd) {
            makeReg = 2;                               // common
        } else if (op - 6 > 0xd4) {
            return;
        } else {
            switch (op) {
            case 6: case 8: case 0xe: case 0x1f: case 0x20: case 0x22: case 0x29: case 0x2a: case 0x2e:
            case 0x30: case 0x33: case 0x34: case 0x35: case 0x3a: case 0xa3: case 0xc1: case 200:
            case 0xc9: case 0xca: case 0xcb: case 0xcc: case 0xcd: case 0xce: case 0xcf: case 0xd9:
            case 0xda:
                makeReg = 2;
                break;
            case 0x1e: case 0x21:
                if (d != 0) {
                    d->sym = &tls_113f4[0x99];
                    return;
                }
                regno = 0x99;
                makeReg = 1;
                break;
            case 0x25: case 0x26: case 0x27: case 0x28:
                if (d != 0)
                    return;
                regno = 0x161;
                makeReg = 1;
                break;
            case 0x23: case 0x2b: case 0x2d: case 0x32:
                makeReg = 2;
                break;
            case 0x2c: case 0x31:
                d = FindSrcRegInterf(t, &tls_113f4[0x9e]);
                d->sym = &tls_113f4[0x161];
                makeReg = 1;
                break;
            default:
                return;
            }
        }
    } else {
        if (op - 0x1c0 > 0xd8)
            return;
        switch (op) {
        case 0x1c9: case 0x1e3:
            makeReg = 2;
            break;
        case 0x1cb: case 0x1cc:
            d = FindSrcRegInterf(t, &tls_113f4[0x9e]);
            d->sym = &tls_113f4[0x161];
            makeReg = 1;
            break;
        case 0x1ce:
            makeReg = 2;
            break;
        case 0x298:
            if (*(int *)((char *)t->src + 0x18) != 0x6e2)
                return;
            makeReg = 2;
            break;
        default:
            return;
        }
    }
    if (makeReg == 1 || (makeReg == 2 && d == 0))
        AppendDst(t, MakePhysReg(regno, g_103fa828));
}
