// Lowering of a call tuple. Every branch of the original has a path here.
#include "fleet/lowerw_s007.h"
#include "accessors.h"

CHECKED_READ(kind)

struct tagFUNC {
    void *sym;
    unsigned char flags_e6;
    char pad[0x30];
};

struct ExtTuple {
    void *vtable;
    ExtTuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned bits;
    int field_14;
    ExtTuple *prev;
    unsigned flags_1c;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    ExtTuple *src;
    ExtTuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;
    unsigned char field_41;             // a byte of the call's flag word
};

extern "C" void __fastcall WvmLoOperand(tagFUNC *, Tuple *);
extern "C" void *__fastcall GetCallSignature(Tuple *);

extern "C" Tuple *__fastcall WvmMakeCall(void *, void *, int, void *, int);
extern "C" Tuple *__fastcall WvmMakeInstr(int, void *, void *);
extern "C" void *__fastcall SymMakeUserVar(void *);
extern "C" Tuple *__fastcall MakeIndir(int, void *, void *, int, int);
extern "C" void *WvmIndirCallSymbol;
extern "C" void *g_103f99c4, *g_103fa120;
extern "C" int tls_index;

static ExtTuple *ext(Tuple *t) { return (ExtTuple *)t; }

// @ 0x100eb2a0 open 52% frame: the original homes ECX and several locals in an EBP frame and passes a four-word argument
// block to WvmMakeCall; plain source builds the block in a different register order.
void __fastcall WvmLoCall(tagFUNC *func, Tuple *t)
{
    ExtTuple *x = ext(t);
    ExtTuple *src = x->src;
    ExtTuple *dst = (ExtTuple *)x->bits;
    int opcode = 0x61b;
    unsigned char flag = 1;
    void *signature = 0;
    int byref = 0;
    ExtTuple *argv = 0;

    if (Read_kind(src) == 4) {
        ExtTuple *sym = (ExtTuple *)src->field_24;
        ExtTuple *desc = sym ? (ExtTuple *)sym->prev : 0;
        if (desc && (int)Read_kind(desc) >= 0 && (int)Read_kind(desc) <= 5) {
            byref = 1;
            if (!(x->field_41 & 8))
                opcode = 0x61b + ((x->field_41 & 4) ? 2 : 0);
            else
                opcode = 0x61b;
            signature = GetCallSignature(t);
        } else {
            if (x->field_41 & 8)
                opcode = 0x68e;
        }
    }

    if (Read_kind(src) == 4) {
        ExtTuple *sym = (ExtTuple *)src->field_24;
        ExtTuple *desc = sym ? (ExtTuple *)sym->prev : 0;
        if (desc && (int)Read_kind(desc) >= 0 && (int)Read_kind(desc) <= 5) {
            argv = (ExtTuple *)x->field_3c;
            if (!argv) {
                argv = (ExtTuple *)getmem(0, 0x10);
                argv->next = 0;
                argv->opcode = (int)signature;
                argv->src = src;
            }
        }
    }

    ExtTuple *arg = (ExtTuple *)(unsigned)src->field_24;
    if (arg && arg->prev) {
        ExtTuple *use = (ExtTuple *)arg->prev;
        if (Read_kind(use) == 0x12 && use->field_48 == 0x553) {
            // cold: a CIL call leaf forces an indirect call through the descriptor symbol
            void *sym = SymMakeUserVar((void *)src->field_24);
            void *args[1];
            args[0] = (void *)x->bits;
            argv = (ExtTuple *)MakeIndir(0x4fe, args, sym, 0, 0);
        } else {
            WvmLoOperand(func, (Tuple *)use);
        }
    }

    if (byref) {
        if (x->dst) {
            if (!(func->flags_e6 & 1)) {
                void *args[4];
                args[0] = (void *)x->bits;
                args[1] = (void *)(unsigned char)x->field_40;
                args[2] = signature;
                args[3] = argv;
                WvmMakeCall((void *)opcode, args, 4, func, 0);
            }
        } else {
            void *args[4];
            args[0] = (void *)x->bits;
            args[1] = (void *)(unsigned char)x->field_40;
            args[2] = signature;
            args[3] = argv;
            WvmMakeCall((void *)opcode, args, 4, func, 0);
        }
    } else {
        if (x->dst) {
            void *args[1];
            args[0] = signature;
            WvmMakeInstr(0x671, args, 0);
        }
    }
}
