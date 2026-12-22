// Remaining mdmisc lowering routines, reconstructed from their disassembly.
#include "internal.h"
#include "accessors.h"

CHECKED_READ(src)

CHECKED_READ(kind)

CHECKED_READ(opcode)

struct tagSYMBOL;
struct tagFUNC { char pad[8]; };

extern int tls_index;
extern void *g_103fa80c;
extern void *g_103fa814;
extern int RegAttrib[];
extern int AlignmentInfo[];
extern void *g_103fa808;
extern void *g_103fa818;
extern void *g_103fa824;

void __fastcall Remove(Tuple *t);
unsigned __fastcall MapOpcode(unsigned op);
void __fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned op);
Tuple *__fastcall FindPrevOpcode(Tuple *t, unsigned op);
Tuple *__fastcall FindPrevInstrBB(Tuple *t);
void __fastcall MdmEnsureSegNotIllegalEnd(tagFUNC *, Tuple *, Tuple *);
void __fastcall set_region(Tuple *t, void *region);
unsigned __fastcall MdmOprEncodeCost(Tuple *t);
int __fastcall csize(Tuple *t);
int __fastcall decode(void *op, int, int, int, int, void *);
Tuple *__fastcall MakeInstr(unsigned op, TupleType type, Tuple *a, void *, void *extra);
Tuple *__fastcall FindReg(tagBLOCK *b, unsigned reg);
Tuple *__fastcall MakeEa(TupleType type, Tuple *a, Tuple *b, void *, void *);
Tuple *__fastcall MakeUnary(unsigned op, TupleType type, Tuple *a, void *, void *extra);
Tuple *__fastcall FindNextOpcodeBB(Tuple *t, unsigned op);
Tuple *__fastcall MscGetCorrespondingXMMRegister(int, int);
Tuple *__fastcall MakePhysReg(unsigned reg, TupleType type, void *, void *);
Tuple *__fastcall MakeTmpVar(TupleType type, void *);
int __fastcall alloalign(int);
int __fastcall align_from_coff_scn_align(int);
void __fastcall to_be_emitted(tagSYMBOL *sym);

// Offset into the thread block where the read-mostly compiler state lives.
struct Tls4 { char pad[8]; char state[0x123ec]; int flag; int spare[0x200]; };
extern __declspec(thread) Tls4 tls_4;

// @ 0x1013e8c0 open schedule: the profile reorders the opcode dispatch and the two-level operand checks
void __fastcall MdmFixOpcodeForMemToReg(Tuple *t, Tuple *)
{
    unsigned op = t->opcode;
    if (op == 0x32)
        return;
    if (op == 0x13b || op == 0x154 || op == 0x159 || op == 0x15a)
        return;
    if (op != 0x155)
        return;
    Tuple *a = t->src;
    Tuple *b = t->dst;
    if (a->kind != 1 || b->kind != 1 || b->reg != a->reg) {
        Remove(t);
        return;
    }
    Tuple *p = a->prev;
    if (a->kind == 1 && p && p->kind == 7 && p->reg == 0 && p->field_2c == 0) {
        t->opcode = MapOpcode(0x2a4);
        ReplaceSrc(t, p, a);
    }
}

// @ 0x1018f410 open layout: the rare opcode windows were moved to a cold block by the profile
int __fastcall MdmHoistIntrinsicCalls(unsigned short op)
{
    unsigned v = op;
    if (v <= 0x34c) {
        if (v < 0x34b) {
            if (v < 0xa3)
                return 0;
            if (v <= 0xa4 || v == 0xde)
                return 1;
            if (v <= 0xa7 || v == 0xaa)
                return 2;
            return 0;
        }
        return 1;
    }
    if (v <= 0x34f)
        return 2;
    if (v <= 0x736)
        return 0;
    if (v <= 0x738)
        return 2;
    if (v <= 0x73d)
        return 0;
    if (v <= 0x741)
        return 2;
    return 0;
}

void __fastcall MdmPatchSetJmps(tagFUNC *func);

// @ 0x1006cef0 open schedule: the two register-class loops and their TLS base loads are ordered differently
void __fastcall MdmRegArgInfoClear()
{
    for (unsigned i = 0x7d00, r = 0x500; r <= 0x53c; r += 4, i += 0x64) {
        if ((RegAttrib[r / 4] & 3) == 1)
            RegAttrib[r / 4] &= ~2;
    }
    for (unsigned r = 4, off = 0x64; r <= 0x40; r += 4, off += 0x64) {
        if ((RegAttrib[r / 4] & 3) == 1)
            RegAttrib[r / 4] &= ~2;
    }
}

// @ 0x1011b7e0 open 56% regalloc: the 64-bit displacement test and the many early exits use different registers
long __fastcall MdAdjustBranchLength(Tuple **pp, long bias, unsigned char c, long delta, tagSYMBOL *sym)
{
    Tuple *t = *pp;
    Tuple *a = t->src;
    if (a->kind != 4)
        return 0;
    tagSYM *s = a->sym;
    if (((unsigned char *)s)[0x34] != 3)
        return 0;
    Tuple *b = *(Tuple **)((char *)s + 0x37);
    int disp = *(int *)((char *)b + 0x18);
    if (*(unsigned char *)((char *)b + 0x24) != c) {
        disp += (int)delta - bias;
        if (delta) {
            if (Read_opcode(b) != (unsigned)delta)
                return 0;
            if (disp > 0x7f || disp < -0x80)
                return -1;
            return 0;
        }
    }
    if (Read_opcode(t) == 0xff)
        return 0;
    if (Read_opcode(t) == 0x100) {
        t->opcode = MapOpcode(0x145);
        t->field_24 = csize(t);
        return (int)t->field_24 - c;
    }
    return 0;
}

unsigned __fastcall MdmDefCost(Tuple *t);

// @ 0x1011a7f0 open frame: the stack cookie and the TLS test shape differ, and rare opcodes moved to a cold block
void __fastcall MdmEnsureFuncHotPatchable(tagFUNC *func)
{
    if (*(int *)((char *)tls_4.state + 0x123ec) != 0)
        return;
    Tuple *p = *(Tuple **)((char *)func + 8);
    p = *(Tuple **)((char *)p + 0);
    Tuple *t = *(Tuple **)((char *)p + 0x1c);
    while (t) {
        if ((t->flags & 1) || t->kind == 0x1a)
            break;
        t = t->next;
    }
    if (!t)
        return;
    unsigned op = t->opcode;
    unsigned short decoded = decode(&op, 0, 0, 0, 0, 0);
    t->opcode = MapOpcode(op);
    if (decoded == 1)
        return;
    if (decoded >= 0x81 && decoded <= 0x82)
        return;
    if (decoded > 0x1fe) {
        Tuple *v = *(Tuple **)&g_103fa824;
        MakeInstr(0x16a, *(TupleType *)&v->type, v, Tuple::InsertBefore, t);
    }
}

// @ 0x101046e0 open 56% layout: the cold repair path and the 0x59f search were moved away by the profile
void __fastcall MdmEnsureNotIllegalEnd(tagFUNC *func)
{
    Tuple *t = *(Tuple **)((char *)func + 8);
    Tuple *b = *(Tuple **)((char *)t + 0);
    Tuple *found = FindNextOpcode(*(Tuple **)((char *)b + 0x1c), 0x54e);
    if (!found) {
        Tuple *last = *(Tuple **)(*(char **)(*(Tuple **)((char *)t + 4) + 0x20) + 0x18);
        MdmEnsureSegNotIllegalEnd(func, last, found);
        return;
    }
    Tuple *p = FindPrevInstrBB(found);
    if (!p || Read_kind(p) != 0xe)
        return;
    Tuple *c = Tuple::MakeIntConst(*(TupleType *)&g_103fa80c, 3);
    Tuple *u = Tuple::MakeUnaryNoDst(0xfb, *(TupleType *)&g_103fa814, c, Tuple::InsertBefore, found);
    set_region(u, *(void **)((char *)p + 0x1c));
    u->field_2c = p->field_2c;
}

// @ 0x100864f0 open schedule: the XMM fallback and the two register-class tests are ordered differently
Tuple *__fastcall MdmGenRegRestore(tagFUNC *func, int reg, Tuple *where)
{
    int off = reg * 0x64;
    TupleType ty = *(TupleType *)((char *)tls_4.state + 0x113f4 + off);
    unsigned base = (ty.bits >> 12) & 0x1f;
    int mask = (1u << base) & 0x1e;
    int k = mask ? -1 : 0;
    Tuple *r = *(Tuple **)((char *)func + 8);
    if (mask & 0x1e) {
        Tuple *p = *(Tuple **)&g_103fa808;
        Tuple *s = *(Tuple **)((char *)p + 0x116d8 + reg * 4);
        Tuple *pr = MakePhysReg(0x141, ty, s, Tuple::InsertAfter);
        return MakeUnary(k + 0x141, ty, pr, Tuple::InsertAfter, where);
    }
    Tuple *x = MscGetCorrespondingXMMRegister(*(int *)((char *)tls_4.state + 0x113f4) + off, 1);
    ty = *(TupleType *)((char *)x + 0x20);
    Tuple *p = *(Tuple **)&g_103fa818;
    Tuple *s = *(Tuple **)((char *)p + 0x116d8 + reg * 4);
    Tuple *pr = MakePhysReg(0x141, ty, s, Tuple::InsertAfter);
    return MakeUnary(k + 0x141, ty, pr, Tuple::InsertAfter, where);
}

int __fastcall MdmDataAlignment(tagSYMBOL *sym);

// @ 0x10141850 open 64% schedule: the 64-bit range test and the reg-class checks use different branch shapes
int __fastcall MdmCanShortenLoadImmedWithReg(Tuple *t, Tuple *other, tagSYM *sym)
{
    __int64 a = *(int *)((char *)Read_src(t) + 0x28) + ((__int64)*(int *)((char *)Read_src(t) + 0x2c) << 32);
    __int64 b = *(int *)((char *)other + 0x28) + ((__int64)*(int *)((char *)other + 0x2c) << 32);
    __int64 d = a - b + 0x80;
    if ((unsigned)(d >> 32) > 0 || (unsigned)d > 0xff)
        return 0;
    Tuple *dst = t->dst;
    unsigned type = *(unsigned short *)((char *)dst + 0x10) & 0xfff;
    if (type > (unsigned)(sym->field_24 >> 3))
        return 0;
    int c = 0;
    if (*(int *)((char *)*(Tuple **)((char *)sym + 0xc) + 0x20) < 9)
        c = 1;
    if (*(int *)((char *)*(Tuple **)((char *)Read_src(dst) + 0xc) + 0x20) >= 9)
        c = 0;
    if ((unsigned)d < 0x80)
        return 2 - c;
    return 0;
}

// @ 0x10086410 open schedule: the XMM fallback and the two register-class tests are ordered differently
Tuple *__fastcall MdmGenRegSave(tagFUNC *func, int reg, Tuple *where)
{
    int off = reg * 0x64;
    TupleType ty = *(TupleType *)((char *)tls_4.state + 0x113f4 + off);
    unsigned base = (ty.bits >> 12) & 0x1f;
    int mask = (1u << base) & 0x1e;
    int k = mask ? -1 : 0;
    Tuple *r = *(Tuple **)((char *)func + 8);
    Tuple *p = *(Tuple **)&g_103fa808;
    Tuple *s = *(Tuple **)((char *)p + 0x116d8 + reg * 4);
    if (mask & 0x1e) {
        Tuple *tmp = MakeTmpVar(ty, s);
        *(Tuple **)((char *)func + 0x116d8 + reg * 4) = tmp;
        Tuple *pr = MakePhysReg(0x141, ty, s, Tuple::InsertAfter);
        return MakeUnary(k + 0x141, ty, pr, Tuple::InsertAfter, where);
    }
    Tuple *x = MscGetCorrespondingXMMRegister(*(int *)((char *)tls_4.state + 0x113f4) + off, 1);
    ty = *(TupleType *)((char *)x + 0x20);
    Tuple *pr = MakePhysReg(0x141, ty, s, Tuple::InsertAfter);
    return MakeUnary(k + 0x141, ty, pr, Tuple::InsertAfter, where);
}
