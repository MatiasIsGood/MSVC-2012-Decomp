// Saving the callee-saved registers around a call: chooses which pushes are needed.
#include "tuple.h"
#include "sym.h"

struct tagFUNC {
    char pad_0[8];
    void *field_8;             // 0x8
    char pad_c[0x4c];
    void *field_58;            // 0x58
    char pad_5c[0x18];
    void *field_74;            // 0x74
    void *field_78;            // 0x78
    char pad_7c[0x1c];
    int field_98;              // 0x98
    char pad_9c[0x10];
    int field_ac;              // 0xac
    char pad_b0[0x34];
    int field_e4;              // 0xe4
    int field_e8;              // 0xe8
};

// One register of the function's register table.
struct RegTableEntry {
    char field_0[9];
    unsigned char used;        // 0x9: 0x10 once the function uses the register
    char field_a[0x22];
    unsigned long field_2c;    // 0x2c
    char field_30[0x34];
};

struct PushState {
    char pad_0[0x8];
    int field_8;               // 0x8
    char pad_c[0x113e8];
    RegTableEntry *regs;       // 0x113f4
    char pad_113f8[0x116c];
    int field_1195c;           // 0x1195c
    int field_11964;           // 0x11964
};

extern const unsigned long RegAttrib[];
extern __declspec(thread) PushState *tls_0;
extern __declspec(thread) int tls_index;
extern const TupleType g_103fa808, g_103fa814;

Tuple *__fastcall LoMakePushReg(int reg, Tuple *t);
Tuple *__fastcall MdmMakePushReg(int reg, Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall MdmIsOneOfFrameRegs(tagFUNC *f, int reg);
Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
Tuple *__fastcall AppendSrc(Tuple *a, Tuple *b);
Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

// @ 0x100933b0 open 36% partial: entry flag extraction, the two register scans and the push/except tail are transcribed; the field_58/field_74/field_78 branches and most cold blocks are not reconstructed
Tuple *__fastcall SavePushCallees(tagFUNC *func, Tuple *t, int flag)
{
    Tuple *last = t;
    int saved = 0;
    unsigned offset = 0x64;
    int i;

    func->field_98 = ((unsigned char)func->field_e8) >> 7;

    // First scan: every callee-saved register the function uses gets counted.
    for (i = 1; i <= 0x10; i++, offset += 0x64) {
        if ((RegAttrib[i] & 3) != 1)
            break;
        if (tls_0->regs[i].used & 0x10)
            break;
    }

    flag -= saved;

    if (func->field_e8 & 0x4000000) {
        // rare: the register is home already
    } else if (func->field_58) {
        // ...
    } else if (*(int *)((char *)func->field_78 + 0x20) != 5) {
        // ...
    } else if (func->field_e8 & 0x10000000) {
        // ...
    } else if (*(int *)((char *)func->field_74 + 0x20) != 5) {
        // ...
    }

    // Second scan, now making the pushes.
    offset = 0x64;
    for (i = 1; i <= 0x10; i++, offset += 0x64) {
        unsigned long bit;
        Tuple *p;
        if ((RegAttrib[i] & 3) != 1)
            break;
        if (!(tls_0->regs[i].used & 0x10))
            continue;
        bit = 1 << (tls_0->regs[i].field_2c + (i >= 0x10 ? 0x10 : 0));
        if (!(func->field_ac & bit))
            continue;
        if (MdmIsOneOfFrameRegs(func, i)) {
            saved++;
            continue;
        }
        if (flag > 0) {
            flag--;
            continue;
        }
        p = LoMakePushReg(i, last);
        p->opcode = MapOpcode(0x81);
        last = p;
        tls_0->field_11964++;
        func->field_98++;
    }

    if (func->field_e4 & 0x80000) {
        Tuple *p;
        Tuple *x;
        last = MakeUnary(0x13b, g_103fa808, MakePhysReg(6, g_103fa808), MakePhysReg(5, g_103fa808),
                         InsertAfter, last);
        x = FindNext(*(Tuple **)((char *)*(void **)((char *)func + 8) + 0x1c), 0x16);
        if (x->opcode == 0x595) {
            Tuple *e = MakeExcept(0x577, g_103fa814);
            e->line = x->line;
            AppendSrc(e, MakePhysReg(6, g_103fa808));
            InsertAfter(x, e);
        }
        p = MdmMakePushReg(i, last);
        tls_0->field_11964++;
        func->field_98++;
        last = p;
    }

    return last;
}
