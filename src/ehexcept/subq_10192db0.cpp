// ehexcept.obj: pops the EH states of one call's saved operands.

struct Tuple;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
};

struct _eh_info;
struct _eh_list {
    _eh_list *next;                                     // 0
    _eh_list *prev;                                     // 4
    _eh_list *tail;                                     // 8
    _eh_info *info;                                     // 0xc
};

struct _eh_info {
    _eh_info *hashNext, *next, *stackNext, *original;    // 0x00
    union {
        unsigned char kind;                             // 0x10
        struct {
            unsigned field_10 : 8;
            unsigned hasFlag : 1;
            unsigned field_11 : 1;
            unsigned keepLabel : 1;
        };
    };
    int state;                                          // 0x14
    int previousState;                                  // 0x18
};

struct OPPUSHSTATE {
    int field_0, field_4, field_8, field_c, field_10, field_14, field_18;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; void *sym; };                  // 0x24
    union { int field_28; void *reg; };                  // 0x28
    union { int field_2c; void *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    union { int field_3c; Tuple *condSetterList; Tuple *inlineList; };  // 0x3c
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;                                     // 0xe4
};

extern __declspec(thread) _eh_info *tls_db40;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) tagFUNC *tls_dccc;
extern TupleType g_103fa54c;
extern TupleType g_103fa550;

char *__fastcall getmem(unsigned pool, unsigned size);
_eh_info *__fastcall ehstate_pop();
void __fastcall ehstate_push(_eh_info *info);
_eh_list *__fastcall ehlist_add(_eh_list *head, _eh_info *info);
Tuple *__fastcall EhgUpdateEhState(int from, int to, _eh_info *info, Tuple *where);
int __fastcall EhSyncCheckDead(Tuple *t, _eh_info *info);
void __fastcall EhSyncCleanDtor(Tuple *t, _eh_info *info, _eh_info *arg);
_eh_info *__fastcall new_copy_ehinfo(_eh_info *src);

// @ 0x10192db0 open 86% layout: profile block order (the sync/tmp-except path and the EH-state bookkeeping are cold in the original) plus register picks; frame and instruction set now match
int __fastcall pop_mbargs(Tuple *t, int sync, int numbering)
{
    int count = ((OPPUSHSTATE *)t->field_3c)->field_0;
    int startState = tls_db40->state;
    int r1 = 0, r2 = 0;
    _eh_list *list = 0;
    _eh_info *info;
    for (;;) {
        info = ehstate_pop();
        if (info->kind == 3) {
            list = ehlist_add(list, info);
            continue;
        }
        if (sync) {
            if (tls_dcf4 && !(tls_dccc->flags & 0x20)) {
                Tuple *e = Tuple::MakeExcept(0x57a, g_103fa54c);
                Tuple::InsertBefore(t, e);
                OPPUSHSTATE *p = (OPPUSHSTATE *)getmem(0, 0x1c);
                e->field_3c = (int)p;
                p->field_4 = (int)info;
            }
        } else if (numbering)
            EhSyncCleanDtor(t, info, (_eh_info *)((OPPUSHSTATE *)t->field_3c)->field_4);
        else if (EhSyncCheckDead(t, info))
            r2 |= 1;
        else
            r1 |= 1;
        if (--count <= 0)
            break;
    }
    if (sync) {
        int from;
        _eh_info *copy = 0;
        if (list) {
            Tuple *where = t;
            for (_eh_list *item = list->tail; item; item = item->prev) {
                copy = new_copy_ehinfo(item->info);
                Tuple *e = Tuple::MakeExcept(0x579, g_103fa54c);
                Tuple::InsertBefore(where, e);
                OPPUSHSTATE *p = (OPPUSHSTATE *)getmem(0, 0x1c);
                e->field_3c = (int)p;
                p->field_4 = (int)copy;
                where = e;
                ehstate_push(copy);
            }
            from = copy->state;
        } else
            from = info->previousState;
        Tuple *made = EhgUpdateEhState(from, startState, info, t);
        if (t->dst) {
            OPPUSHSTATE *tp = (OPPUSHSTATE *)t->field_3c;
            OPPUSHSTATE *mp = (OPPUSHSTATE *)made->field_3c;
            tp->field_4 = mp->field_4;
            tp->field_8 = mp->field_8;
            if (made->type.bits != g_103fa550.bits) {
                Tuple::ChangeLeafType(t->dst, made->type);
                t->type = made->type;
            }
            Tuple *s = made->src;
            if (s) {
                Tuple::UnlinkSrc(made, s);
                Tuple::AppendSrc(t, s);
            }
            Tuple::Remove(made, 0);
        } else
            Tuple::Remove(t, 0);
    } else if (list) {
        for (_eh_list *item = list->tail; item; item = item->prev)
            ehstate_push(item->info);
    }
    return (r1 << 1) | r2;
}
