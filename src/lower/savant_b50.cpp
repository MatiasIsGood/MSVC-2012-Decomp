// lowerw.obj: converting the type of a lowered operation's source and destination operands.
// Tuple and TupleType are declared as this function sees them; src/include/tuple.h has the full layout.

// Enums whose names the function signatures carry.
enum TyBaseType { TBT_INT = 2 };
enum TyFEAlign { TFA_DEFAULT = 0 };
enum SR_Action { SR_ACTION_UNKNOWN = 0, SR_ACTION_1 = 1, SR_ACTION_2 = 2, SR_ACTION_3 = 3, SR_ACTION_4 = 4 };

class TupleType {
public:
    unsigned bits;                                              // 0x0
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;                                       // ?GetIndex@TupleType@@QBEHXZ
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
    void Init(TyBaseType, unsigned short, TyFEAlign);            // ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z
    int IsCompatibleWith(TupleType other) const;                // ?IsCompatibleWith@TupleType@@QBEHV1@@Z
};

class Tuple {
public:
    void *vtable;                                               // 0x0
    Tuple *next;                                                // 0x4
    int opcode;                                                 // 0x8
    unsigned char kind;                                         // 0xc
    unsigned char flags;                                        // 0xd
    unsigned char field_e;                                      // 0xe
    unsigned char condition;                                    // 0xf
    TupleType type;                                             // 0x10
    int field_14;                                               // 0x14
    Tuple *prev;                                                // 0x18
    int field_1c;                                               // 0x1c
    unsigned short line;                                        // 0x20
    unsigned short field_22;                                    // 0x22
    int field_24;                                               // 0x24
    int field_28;                                               // 0x28
    int field_2c;                                               // 0x2c
    Tuple *src;                                                 // 0x30
    Tuple *dst;                                                 // 0x34
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                                          void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    void set_ssa_DefNo(unsigned value);
};

// The conversion-operation id: g_103fa0c8[source base type]->map[destination base type].
enum LoCvtOp {
    LO_CVT_0 = 0, LO_CVT_1, LO_CVT_2, LO_CVT_3, LO_CVT_4, LO_CVT_5, LO_CVT_6, LO_CVT_7,
    LO_CVT_8, LO_CVT_9, LO_CVT_A, LO_CVT_B, LO_CVT_C, LO_CVT_D, LO_CVT_E, LO_CVT_F,
    LO_CVT_NONE = 0x11,
};

template <class T> class BaseTypeMap {
public:
    T map[7];
};

extern BaseTypeMap<const BaseTypeMap<LoCvtOp> *> g_103fa0c8;
extern TupleType g_103fa108, g_103fa10c, g_103fa114, g_103fa118, g_103fa11c, g_103fa124, g_103fa128, g_103fa12c;
extern unsigned long g_103f9d10[];
extern const unsigned char g_1003ac88[];

Tuple *__fastcall WvmMakeInstr(unsigned long opcode, TupleType type);
Tuple *__fastcall WvmMakeUnary(unsigned long opcode, TupleType type, Tuple *src);
void __fastcall assert(const unsigned char *file, int line);

// @ 0x101b0520 open 75% regalloc: the case bodies and the dispatch are reproduced; c2 keeps different values in registers and the profile's block order is not reproduced
void __fastcall WvmLoConvert(Tuple *t, unsigned char flag)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    TupleType st = src->type;
    TupleType dt = dst->type;
    unsigned sl, dl;

    if ((src->flags & 0x80) || (((1 << src->kind) & 6) && (((unsigned char *)src->field_24)[0xa] & 0x40))) {
        WvmMakeInstr(0x642, g_103fa10c);
    } else if (st.bits == dt.bits && (st.bits & 0x1f000) != 0x5000 && !flag) {
        return;
    }

    int sb = (st.bits >> 12) & 0x1f;
    int db = (dt.bits >> 12) & 0x1f;
    LoCvtOp op = (LoCvtOp)g_103fa0c8.map[sb]->map[db];

    switch (op) {
    case LO_CVT_0:
        sl = st.bits & 0xfff;
        dl = dt.bits & 0xfff;
        if (dl > sl && dl == 4 && !flag)
            return;
        WvmMakeInstr(g_103f9d10[dt.GetIndex()], dt);
        break;

    case LO_CVT_1:
    case LO_CVT_2:
        sl = st.bits & 0xfff;
        dl = dt.bits & 0xfff;
        if (dl > sl) {
            if (dl == 4 && !flag)
                return;
            if (dl > sl) {
                if (TupleType::EquivType(dt, g_103fa11c))
                    WvmMakeInstr(0x647, g_103fa118);
                else
                    WvmMakeInstr(0x646, g_103fa118);
            }
        }
        if (TupleType::EquivType(st, g_103fa128) && dl < sl) {
            if (TupleType::EquivType(*(TupleType *)&dl, *(TupleType *)&sl))
                WvmMakeInstr(0x646, g_103fa118);
            else
                assert(g_1003ac88, 0x15ac);
        }
        if (dl < 4 || flag)
            WvmMakeInstr(g_103f9d10[dt.GetIndex()], dt);
        break;

    case LO_CVT_3:
    case LO_CVT_7:
    case LO_CVT_B:
        sl = st.bits & 0xfff;
        if (sl < 4) {
            if (sb == 1) {
                WvmMakeInstr(0x646, g_103fa10c);
            } else {
                bool same = TupleType::EquivType(dt, g_103fa114);
                Tuple *c = Tuple::MakeIntConst(g_103fa10c, same ? -1 : 255);
                WvmMakeUnary(0x5f2, g_103fa10c, c);
                WvmMakeInstr(0x665, g_103fa10c);
            }
        }
        if (sb == 2)
            WvmMakeInstr(0x663, g_103fa124);
        WvmMakeInstr((dt.bits & 0xfff) == 4 ? 0x648 : 0x649, g_103fa108);
        break;

    case LO_CVT_4:
    case LO_CVT_5:
    case LO_CVT_6:
    case LO_CVT_8:
    case LO_CVT_9:
    case LO_CVT_A:
        sl = st.bits & 0xfff;
        dl = dt.bits & 0xfff;
        if (!flag) {
            if (dl > sl) {
                if (dl == 4)
                    return;
            } else if (dl == sl) {
                if (dl >= 4 || sb == db)
                    return;
            }
        }
        if (sb == 2 && dl == 8)
            WvmMakeInstr(0x64d, dt);
        else
            WvmMakeInstr(g_103f9d10[dt.GetIndex()], dt);
        break;

    case LO_CVT_C:
    case LO_CVT_D:
    case LO_CVT_E:
        if ((st.bits & 0xfff) == 4)
            WvmMakeInstr(0x649, g_103fa124);
        dl = dt.bits & 0xfff;
        if (dl > 4) {
            if (op == LO_CVT_D)
                WvmMakeInstr(0x64d, g_103fa11c);
            else
                WvmMakeInstr(0x647, g_103fa128);
            return;
        }
        WvmMakeInstr(db == 2 ? 0x646 : 0x64c, dt);
        if (dl >= 4)
            return;
        if (db == 1) {
            WvmMakeInstr(TupleType::EquivType(dt, g_103fa12c) ? 0x645 : 0x644, g_103fa10c);
            return;
        }
        {
            bool same = TupleType::EquivType(dt, g_103fa114);
            Tuple *c = Tuple::MakeIntConst(g_103fa10c, same ? -1 : 255);
            WvmMakeUnary(0x5f2, g_103fa10c, c);
            WvmMakeInstr(0x665, g_103fa10c);
        }
        break;

    case LO_CVT_F:
        WvmMakeInstr((dt.bits & 0xfff) == 8 ? 0x649 : 0x648, dt);
        break;
    }
}

// lur.obj: turning a variable shift into a rotate when the amount is a multiple of 8.

struct tagLOOP;

unsigned __fastcall LurIsIvInstr(Tuple *t, SR_Action action);
Tuple *__fastcall LurTryStrengthReduceVar(tagLOOP *loop, Tuple *t, TupleType type, SR_Action action);
void __fastcall SduRemoveTree(Tuple *t);
void __fastcall LurInsertTreeForSrc(Tuple *a, Tuple *b);
unsigned __fastcall MapOpcode(unsigned long op, unsigned long arg);

extern "C" const unsigned long g_10001a40[];           // RegAttrib: one attribute byte every 4 bytes
extern "C" __declspec(thread) int tls_114d4;

// @ 0x1019c280 open 73% regalloc: the checks, calls and the two loops are reproduced; registers and the profile's block order differ
void __fastcall LurTryReplaceShiftByRotate(tagLOOP *loop, Tuple *t)
{
    Tuple *src = t->src;
    if (src->kind != 7)
        return;
    if (src->field_28 != 1 || src->field_2c != 0)
        return;
    Tuple *n = src->next;
    unsigned mask = 1u << n->kind;
    if (!(mask & 6)) {
        if (!(mask & 0x60))
            return;
    }
    if (n->kind == 1) {
        Tuple *r = (Tuple *)n->field_28;
        if (r && r->opcode == 1 && (((const unsigned char *)g_10001a40)[*(unsigned *)((char *)r + 0x20) * 4] & 4))
            return;
    }
    if (!n->prev)
        return;

    unsigned low = t->type.bits & 0xfff;
    TupleType tt;
    tt.Init(TBT_INT, (unsigned short)low, (TyFEAlign)low);
    unsigned savedLow = low;
    Tuple *cur = (Tuple *)n->prev->prev;
    Tuple *saved = cur;
    Tuple *reduced = (Tuple *)tt.bits;
    unsigned width = 4;

    if (low == 4 || low == 8) {
        unsigned action = (low == 4) ? 3 : 4;
        if (LurIsIvInstr(cur, (SR_Action)action)) {
            reduced = LurTryStrengthReduceVar(loop, (low == 4) ? cur : saved, tt, (SR_Action)action);
            tt.bits = (unsigned)reduced;
            cur = reduced;
        }
        if (cur && TupleType::EquivType(cur->type, t->type)) {
            // the reduction is already of the right type: only its operands are fixed up
        } else if (cur) {
            // the temporary that carries out the reduction
            Tuple *tmp = Tuple::MakeTmpUnary(0x514, t->type, cur, 0, 0);
            tmp->field_2c = t->field_2c;
            tmp->src->prev = reduced;
            tmp->src->field_14 &= ~3;
            tmp->dst->set_ssa_DefNo(++tls_114d4);
            tmp->dst->field_14 = (tmp->dst->field_14 & ~1) | 2;
            tmp->dst->prev = tmp;
            reduced = tmp->dst;
            tt.bits = (unsigned)reduced;
        }
        if (cur) {
            Tuple *dst = t->dst;
            mask = 1u << dst->kind;
            if ((mask & 6) && dst->field_24 && ((Tuple *)dst->field_24)->prev) {
                Tuple *use = Tuple::FindUse(t, &saved);
                TupleType useType;
                useType.bits = saved->type.bits;
                Tuple *replaced = Tuple::ReplaceSrc(use, saved, reduced);
                if (!useType.IsCompatibleWith(replaced->type))
                    replaced = Tuple::ChangeLeafType(replaced, useType);
                replaced->prev = reduced;
                replaced->field_14 &= ~3;
                SduRemoveTree(t);
                LurInsertTreeForSrc(use, replaced);
                return;
            }
            // the source has to be replaced first and the opcode remapped
            Tuple::RemoveSrc(t, t->src);
            Tuple *s = t->src;
            saved = s;
            t->opcode = MapOpcode(0x510, s->kind);
            mask = 1u << s->kind;
            if ((mask & 6) && s->field_24 && ((Tuple *)s->field_24)->prev)
                SduRemoveTree((Tuple *)((Tuple *)s->field_24)->prev);
            TupleType tType;
            tType.bits = t->type.bits;
            Tuple *replaced = Tuple::ReplaceSrc(t, saved, reduced);
            if (!tType.IsCompatibleWith(replaced->type)) {
                replaced = Tuple::ChangeLeafType(replaced, tType);
                t->opcode = MapOpcode(0x514, tType.bits);
            }
            t->src->prev = reduced;
            t->src->field_14 &= ~3;
            LurInsertTreeForSrc(t, t->src);
            return;
        }
    }

    // the shift's operand chain is walked until a rotate can be made
    Tuple *e = (Tuple *)t->src->next->prev;
    for (;;) {
        Tuple *leaf = (Tuple *)e->prev;
        if (leaf->opcode == 0x510) {
            unsigned short x = (unsigned short)t->src->next->type.bits ^ (unsigned short)leaf->type.bits;
            if (x & 0xfff)
                return;
            leaf = leaf->src;
            mask = 1u << leaf->kind;
            if (!(mask & 6)) {
                if (!(mask & 0x60))
                    return;
            }
            if (leaf->kind == 1) {
                Tuple *r = (Tuple *)leaf->field_28;
                if (r && r->opcode == 1 &&
                    (((const unsigned char *)g_10001a40)[*(unsigned *)((char *)r + 0x20) * 4] & 4))
                    return;
            }
        } else {
            int d = leaf->opcode - 0x531;
            if (d == 0) {
                leaf = leaf->src;
                Tuple *v = leaf->next;
                if (v->kind != 7)
                    return;
                int amt = v->field_28;
                if (v->field_2c != 0)
                    return;
                if (amt == 0x1f)
                    width = 3;
                else if (amt == 7)
                    width = 1;
                else if (amt == 0xf)
                    width = 2;
                else if (amt != 0x3f)
                    return;
            } else {
                d -= width;
                if (d != 0)
                    return;
                if ((leaf->type.bits & 0x1f000) == 0x1000)
                    return;
                leaf = leaf->src;
                Tuple *v = leaf->next;
                if (v->kind != 7)
                    return;
                int amt = v->field_28;
                if (v->field_2c != 0)
                    return;
                if (amt == 8)
                    width = 1;
                else if (amt == 0x10)
                    width = 2;
                else if (amt == 0x20)
                    width = 3;
                else if (amt != 0x40)
                    return;
            }
            // the rotate count is the shift amount over 8, and it must fit the type
            Tuple *v = leaf->next;
            int amt = v->field_28;
            int count = (amt + 1) / 8;
            if (count > (int)savedLow)
                return;
            mask = 1u << leaf->kind;
            if (!(mask & 6)) {
                if (!(mask & 0x60))
                    return;
            }
            if (leaf->kind == 1) {
                Tuple *r = (Tuple *)leaf->field_28;
                if (r && r->opcode == 1 &&
                    (((const unsigned char *)g_10001a40)[*(unsigned *)((char *)r + 0x20) * 4] & 4))
                    return;
            }
        }
        if (!leaf->prev)
            return;
        e = leaf->prev;
    }
}

// lower.obj: the scratch registers a call needs.

struct tagSYM;
struct tagSYMBOL;
struct tagBV;
class BottomUpInformation;

// A block of a register bit vector in the pool: its size class, two 32-bit words and a link.
struct RegPool {
    unsigned sizeClass;                                     // 0x0
    unsigned bits0;                                         // 0x4
    unsigned bits1;                                         // 0x8
    RegPool *next;                                          // 0xc
};

struct RegPoolHead {
    RegPool *first;                                         // 0x0
    unsigned char pool;                                     // 0x4
};

// One record of the register table (0x64 bytes each) in the thread block.
struct RegRec {
    char field_0[0xc];
    unsigned field_c;                                       // 0xc
    char field_10[0x14];
    unsigned field_24;                                      // 0x24
    unsigned field_28;                                      // 0x28
};

class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
    tagBV *get_ipKilledRegsBv();
};

char *__fastcall getmem(unsigned pool, unsigned size);
Tuple *__fastcall TupleFindDstRegInterf(Tuple *t, tagSYM *sym);
Tuple *__fastcall TupleMakePhysReg(unsigned long reg, TupleType type);
Tuple *__fastcall TupleAppendDst(Tuple *a, Tuple *b);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);

extern "C" __declspec(thread) RegPoolHead *tls_5cc;      // the pool of heads
extern "C" __declspec(thread) RegPool *tls_450[];        // free blocks, by pool
extern "C" __declspec(thread) RegPool *tls_50c[];        // the last block given, by pool
extern "C" __declspec(thread) RegPool *tls_79c;
extern "C" __declspec(thread) char *tls_dccc;
extern "C" __declspec(thread) int tls_dd00;
extern "C" __declspec(thread) char tls_113f4[];
extern "C" int g_103e5f30;                               // CGnodes
extern "C" unsigned long g_100013b0[];                   // BIT_masks
extern "C" unsigned long g_100013b4[];
extern "C" char g_1002bab0[];                            // the RegSetTuple vtable
extern TupleType g_103fa7e4;


// @ 0x100be5f0 open 59% regalloc: the pool search, insert and the register-table scan are reproduced; the register assignment and the profile's block order differ
void __fastcall LoAddCallScratchRegs(Tuple *t)
{
    RegPoolHead *head = tls_5cc;
    if (head) {
        tls_5cc = (RegPoolHead *)head->first;
        head->first = 0;
    } else {
        head = (RegPoolHead *)getmem(1, 8);
    }
    head->pool = 1;

    int bv = 0;
    Tuple *src = t->src;
    if (src->kind == 4) {
        tagSYM *sym = (tagSYM *)src->field_24;
        if (sym && ((unsigned char *)sym)[0x34] == 4 && ((*(unsigned *)((char *)sym + 0x3b) >> 0xf) & 1) &&
            g_103e5f30 != 0) {
            char *info = (char *)((void **)sym)[0x58 / 4];
            if (tls_dd00 == 0 && BottomUpInformation::IsReadDeterministic(*(tagSYMBOL **)(info + 4)) &&
                *(int *)(info + 0x60) != 0 && !(tls_dccc[0xe8] & 0x20))
                bv = (int)((BottomUpInformation *)(info + 0x50))->get_ipKilledRegsBv();
        }
    }

    // the register whose live-range word is already in the pool
    int off = 0x64;
    int reg = 1;
    int word = 0;
    Tuple *leaf = 0;
    for (; reg <= 0x10; reg++, off += 0x64) {
        if (((const unsigned char *)g_10001a40)[reg * 4] & 0xb)
            continue;
        if (bv && !SbvTestBit((tagBV *)bv, reg))
            continue;
        RegRec *rec = (RegRec *)(tls_113f4 + off);
        unsigned code = rec->field_c;
        leaf = t->dst;
        while (leaf) {
            if (leaf->kind == 1) {
                Tuple *s = (Tuple *)leaf->field_28;
                if (s && *(unsigned *)((char *)s + 0xc) == code)
                    break;
            } else if (leaf->kind == 0xa && SbvTestBit((tagBV *)leaf->field_24, word)) {
                break;
            }
            leaf = leaf->next;
        }
        if (leaf) {
            word = reg & ~0x3f;
            break;
        }
    }

    // the rest of the register table
    int idx = 0x70;
    for (int poolOff = 0x2bc0; poolOff <= 0x319c; poolOff += 0x64, idx++) {
        word = idx & ~0x3f;
        if (bv && !leaf) {
            RegPool *node = *(RegPool **)bv;
            while (node && node->sizeClass < (unsigned)word)
                node = node->next;
            if (node && node->sizeClass == (unsigned)word &&
                ((g_100013b0[word & 0x3f] & node->bits0) | (g_100013b4[word & 0x3f] & node->bits1)))
                leaf = (Tuple *)node;
        }
        RegRec *rec = (RegRec *)(tls_113f4 + poolOff);
        unsigned code = rec->field_c;
        Tuple *p = t->dst;
        while (p) {
            if (p->kind == 1) {
                Tuple *s = (Tuple *)p->field_28;
                if (s && *(unsigned *)((char *)s + 0xc) == code)
                    break;
            }
            p = p->next;
        }
        if (!p && !leaf)
            continue;
        // put this word into the pool: find or make its block
        RegPool *node = head->first;
        RegPool **link = &head->first;
        while (node && node->sizeClass < (unsigned)word) {
            link = &node->next;
            node = node->next;
        }
        if (node && node->sizeClass == (unsigned)word) {
            node->bits0 |= g_100013b0[word & 0x3f];
            node->bits1 |= g_100013b4[word & 0x3f];
        } else {
            unsigned pl = head->pool;
            node = tls_450[pl];
            if (!node) {
                char *mem = getmem(pl, 0xa0);
                char *lo = mem + 0x10;
                char *hi = mem + 0x90;
                tls_450[pl] = (RegPool *)lo;
                for (char *q = lo; q < hi; q = (char *)((RegPool *)q)->next)
                    ((RegPool *)q)->next = (RegPool *)(q + 0x10);
                tls_50c[pl] = (RegPool *)hi;
                ((RegPool *)hi)->next = 0;
                node = (RegPool *)lo;
            } else {
                tls_450[pl] = node->next;
            }
            node->next = 0;
            node->bits0 = 0;
            node->bits1 = 0;
            node->sizeClass = word;
            node->next = *link;
            *link = node;
            node->bits0 |= g_100013b0[word & 0x3f];
            node->bits1 |= g_100013b4[word & 0x3f];
        }
    }

    // the register the call needs, and the tuple that carries it
    RegPool *p = head->first;
    while (p) {
        if (p->sizeClass >= 0x40) {
            if (p->sizeClass != 0x40 || !(p->bits1 & 0x10000))
                break;
        }
        p = p->next;
    }
    if (p && !SbvTestBit((tagBV *)p, 0x70))
        p = 0;
    Tuple *interf = TupleFindDstRegInterf(t, (tagSYM *)(tls_113f4 + 0x3200));
    if (!interf)
        TupleAppendDst(t, TupleMakePhysReg(0x80, g_103fa7e4));
    if (!head->first) {
        SbvFree((tagBV *)head);
        return;
    }
    RegPool *block = tls_79c;
    if (block) {
        tls_79c = block->next;
        block->sizeClass = 0;
        block->bits0 = 0;
        block->bits1 = 0;
        block->next = 0;
    } else {
        block = (RegPool *)getmem(0, 0x28);
    }
    block->bits0 |= 1;
    block->sizeClass = 0xa;
    *(void **)block = g_1002bab0;
    block->bits1 = 0x50b;
    ((Tuple *)block)->field_24 = (int)p;
    TupleAppendDst(t, (Tuple *)block);
}
