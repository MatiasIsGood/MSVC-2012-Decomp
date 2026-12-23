// @ 0x100c5070 open 77% regalloc: the original keeps f at [ebp-8] and the thread block at [ebp-0xc] and reuses registers (esi/edi swap) where ours re-promotes; the CxxEH token clear comes out as an and-loop there and stosd here; the OPEHFINALLY/OPEHENDTRY record fields are approximated.
// ehexcept.obj: preprocess the exception-handling tuples of a function, building
// the try/catch/finally records and the label names of the unwind paths.
#include "catch_records.h"

struct tagSYMBOL {
    int field_0;
    char *name;              // 0x04
    char field_8[0x2d];
    unsigned char field_35;  // 0x35
};

struct tagSYM {
    char field_0[8];
    int field_8;              // 0x08
    char field_c[0x2c];
    Tuple *def;               // 0x38
};

struct tagFUNC {
    tagSYMBOL *symbol;        // 0x00
    void *field_4;
    void *graph;              // 0x08
    char field_c[0x3c];
    int field_48;             // 0x48
    char field_4c[0x98];
    unsigned field_e4;        // 0xe4
    unsigned char field_e8;   // 0xe8
    char field_e9[0xdbe3];
    void *field_dccc;         // 0xdccc: the global Function whose entry names the labels
    char field_dcd0[0x38];
};

struct EntryHolder {
    tagSYMBOL *entry;         // 0x00
};

struct tagGRAPHBLOCK {
    char field_0[0x1c];
    Tuple *marker;            // 0x1c
};

struct tagGRAPH {
    tagGRAPHBLOCK *first;     // 0x00
};

extern __declspec(thread) char tls_0[];   // the thread block
extern __declspec(thread) int ssrCxxEHTokens[5];
extern int Wvm_flag;
extern int nextId;
extern char g_1001b0b8[], g_1001b0c8[];

void __fastcall ComEHTryCatchFinallyTransform(tagFUNC *);
Tuple *__fastcall move_na_unwind(Tuple *, Tuple **);
_eh_try_info *__fastcall new_ehtry();
_catch_info *__fastcall new_catch(Tuple *, _eh_try_info *, tagSYMBOL *, tagSYM *, tagSYM *);
void *__fastcall new_finally();
void __fastcall Remove(Tuple *);
Tuple *__fastcall ehtry_pop();
Tuple *__fastcall MakeExcept(unsigned, TupleType);
void __fastcall InsertBefore(Tuple *, Tuple *);
int sprintf_s(char *, unsigned, const char *, ...);

// kinds and opcodes used here
enum { TK_BRANCH = 0x11, TK_INTRINSIC = 0x12, TK_EHINSTR = 0x14, TK_ENTRY = 0x17, TK_LABEL = 0x1a };
enum { OPGOTO = 0x547, OPEHTRY = 0x57d, OPCATCH = 0x57e, OPEHENDTRY = 0x57f, OPEHFINALLY = 0x586, OPEHFAULT = 0x58b };

void __fastcall preprocess_EH(tagFUNC *f, int param_4)
{
    Tuple *nextT;
    int tokens[2];

    tokens[0] = 0;
    f->field_e4 |= 0x10000000;
    if ((f->field_e8 & 2) || (f->field_e4 & 0x800000)) {
        if (*(int *)(tls_0 + 0x123ec) != 0)
            ComEHTryCatchFinallyTransform(f);
    }
    for (int i = 0; i < 5; i++)
        ssrCxxEHTokens[i] = 0;
    *(void **)(tls_0 + 0xdb24) = 0;
    for (Tuple *t = (*(tagGRAPH **)((char *)f + 8))->first->marker; t; t = nextT) {
        nextT = t->next;
        unsigned line = t->line;
        *(int *)(tls_0 + 0xdcbc) = line;
        if (line != 0)
            *(int *)(tls_0 + 0xdcb0) = line + f->field_48;
        switch (t->kind) {
        case TK_BRANCH:
            if (t->opcode == OPGOTO) {
                Tuple *s = t->src;
                if (*(unsigned char *)((char *)s->sym + 0x35) == 'G')
                    nextT = move_na_unwind(t, (Tuple **)tokens);
            }
            break;
        case TK_INTRINSIC:
            if (t->intrinNum == 0x328) {
                int i = 0;
                for (Tuple *s = t->src; s; s = s->next) {
                    tagSYM *sym = s->sym;
                    Tuple *def = sym->def;
                    ssrCxxEHTokens[i] = def->src->field_24;
                    i++;
                    Remove(def);
                }
                Remove(t);
            }
            break;
        case TK_EHINSTR:
            if ((f->field_e4 & 0x800000) != 0) {
                switch (t->opcode) {
                case OPEHTRY: {
                    _eh_try_info *stack = *(_eh_try_info **)(tls_0 + 0xdb24);
                    if (stack && stack->last)
                        stack->last->field_8 = 1;
                    _eh_try_info *try_ = new_ehtry();
                    exceptData(t)->tryInfo = try_;
                    try_->field_28 = (int)t;
                    try_->next = stack;
                    *(void **)(tls_0 + 0xdb24) = try_;
                    break;
                }
                case OPCATCH: {
                    _eh_try_info *stack = *(_eh_try_info **)(tls_0 + 0xdb24);
                    exceptData(t)->handler = new_catch(t, stack, (tagSYMBOL *)exceptData(t)->info,
                                                      (tagSYM *)exceptData(t)->field_8, (tagSYM *)exceptData(t)->handler);
                    exceptData(t)->tryInfo = stack;
                    break;
                }
                case OPEHENDTRY: {
                    _eh_try_info *try_ = *(_eh_try_info **)(tls_0 + 0xdb24);
                    *(void **)(tls_0 + 0xdb24) = try_->next;
                    if (try_->finallyInfo) {
                        TupleType ty;
                        ty.bits = 0x1004;
                        Tuple *x = MakeExcept(try_->finallyInfo->field_0 ? 0x58c : 0x587, ty);
                        x->field_3c = (int)getmem(0, 0x1c);
                        exceptData(x)->tryInfo = try_;
                        exceptData(x)->field_8 = (int)try_->finallyInfo;
                        InsertBefore(t, x);
                    }
                    exceptData(t)->tryInfo = try_;
                    if (*(void **)(tls_0 + 0xdb38) == 0) {
                        *(void **)(tls_0 + 0xdb20) = try_;
                        *(void **)(tls_0 + 0xdb38) = try_;
                    } else {
                        *(void **)(tls_0 + 0xdb38) = try_;
                    }
                    t->line = 0;
                    break;
                }
                case OPEHFINALLY:
                case OPEHFAULT: {
                    _eh_try_info *stack = *(_eh_try_info **)(tls_0 + 0xdb24);
                    void *fin = new_finally();
                    exceptData(t)->field_8 = (int)fin;
                    stack->finallyInfo = (FinallyInfo *)fin;
                    stack->finallyInfo->field_0 = (t->opcode == OPEHFAULT);
                    *(unsigned *)((char *)stack + 0x44) |= 1;
                    exceptData(t)->tryInfo = stack;
                    break;
                }
                }
            }
            break;
        case TK_ENTRY:
            if (param_4 == 0)
                *(Tuple **)(tls_0 + 0xdb14) = t;
            break;
        case TK_LABEL: {
            tagSYMBOL *lab = (tagSYMBOL *)t->sym;
            int state = -1;
            const char *fmt;
            char *name;
            unsigned n;
            for (_eh_try_info *try_ = *(_eh_try_info **)(tls_0 + 0xdb24); try_; try_ = try_->next) {
                if (try_->last == 0 && (try_->finallyInfo == 0 || !(*(unsigned *)((char *)try_ + 0x44) & 1))) {
                    state = try_->field_4;
                    break;
                }
            }
            *(int *)((char *)lab + 0x24) = state;
            if (*(unsigned char *)((char *)lab + 0x35) == 'G')
                fmt = g_1001b0b8;
            else if (*(unsigned char *)((char *)lab + 0x35) == 'H')
                fmt = g_1001b0c8;
            else
                break;
            {
                char *entryName = (*(EntryHolder **)((char *)f + 0xdccc))->entry->name;
                const char *p = entryName + 1;
                while (*entryName++)
                    ;
                n = (unsigned)(entryName - p) + 0x16;
            }
            name = getmem(4, n);
            sprintf_s(name, n, fmt, (*(EntryHolder **)((char *)f + 0xdccc))->entry->name, nextId++);
            t->field_2c = (int)name;
            break;
        }
        }
    }
}
