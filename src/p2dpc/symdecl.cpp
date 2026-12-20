// HLSL symbol declarations.
#include "tuple.h"

struct tagSYM {
    TupleType type;
    char pad_4[8];
    tagSYM *base;                         // 0xc
    char pad_10[0x40];
    unsigned char flags;                       // 0x50
};
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
    template<class T, class Alloc> class vector {
    public:
        void push_back(const T &);
    };
}
struct EmissionInfo {
    char pad[0x24];
    tagSYM *field_24;                     // 0x24
    char pad_28[0x54];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines; // 0x7c
};
extern "C" EmissionInfo *sub_102342d0();
extern "C" int sub_102348a0(tagSYM *);
void assert(const unsigned short *, int);
extern const unsigned short g_1001b140[];
extern char g_100176cc[], g_10019430[], g_1003da30[], g_1003afdc[];
extern char g_1003da34[], g_1003da3c[];

extern TupleType g_103fa598;
extern char g_1003de78[], g_1002bb2c[], g_1003dac8[];

class DPCCodeEmitter {
protected:
    class TextBuffer {
        char pad[0xc4];
    public:
        template<class T> void Append(T);
        void NewLine();
        void __cdecl Format(const char *, ...);
    };
    char pad[0xc];
    Tuple *current;
    int field_10;                         // 0x10
    EmissionInfo *info;
    TextBuffer buf;                       // 0x18
    char pad_dc[0x1c];
    int field_f8;                         // 0xf8

    static int UseArray(tagSYM *);
    static unsigned GetSymHLSLArraySize(tagSYM *);
    void GenPrimType(TupleType);
    void GenDefaultPrimType();
    void GenSymName(tagSYM *, int);
    void GenReinterpreter(TupleType);
    void GenDeclForSymUsingArray(tagSYM *, int);
    void GenDeclFromBaseSym(tagSYM *);
    void GenArrayUse(tagSYM *, unsigned, int);
    void GenSideEffectsForSym(tagSYM *);
    __forceinline void EndLine() {
        info->lines->push_back(current);
        buf.NewLine();
    }
};

// @ 0x1022f3e0 exact
void DPCCodeEmitter::GenDeclFromBaseSym(tagSYM *sym)
{
    int array = UseArray(sym);
    if (!array && sym != sub_102342d0()->field_24) {
        GenPrimType(sym->type);
        buf.Append(g_100176cc);
        GenSymName(sym, 0);
        if (field_f8) {
            buf.Append(g_10019430);
            GenReinterpreter(sym->type);
            buf.Append(g_1003da30);
        }
        buf.Append(g_1003afdc);
    } else {
        if (!array)
            assert(g_1001b140, 0x15b2);
        unsigned size = GetSymHLSLArraySize(sym);
        if (!sub_102348a0(sym)) {
            GenDeclForSymUsingArray(sym, 0);
        } else {
            GenDefaultPrimType();
            GenSymName(sym, 0);
            buf.Format(g_1003da34, size);
        }
    }
    EndLine();

    if (!UseArray(sym)) {
        if (!(sym->flags & 1))
            return;
        GenDefaultPrimType();
        GenSymName(sym, 1);
        buf.Append(g_10019430);
        buf.Append(g_1003da3c);
    } else {
        if (!(sym->flags & 4))
            return;
        GenDeclForSymUsingArray(sym, 1);
    }
    EndLine();
}

// @ 0x10232a60 exact
void DPCCodeEmitter::GenSideEffectsForSym(tagSYM *sym)
{
    if (UseArray(sym)) {
        unsigned size = GetSymHLSLArraySize(sym);
        for (unsigned i = 0; i < size; ++i) {
            buf.Append(g_1003de78);
            GenArrayUse(sym, i, 0);
            buf.Append(g_1003afdc);
            EndLine();
            if (sym->flags & 5) {
                buf.Append(g_1003de78);
                GenArrayUse(sym, i, 1);
                buf.Append(g_1003afdc);
                EndLine();
            }
        }
    } else {
        buf.Append(g_1003de78);
        GenReinterpreter(g_103fa598);
        buf.Append(g_1002bb2c);
        GenSymName(sym, 0);
        buf.Append(g_1003dac8);
        EndLine();
        if (sym->flags & 1) {
            buf.Append(g_1003de78);
            GenSymName(sym, 1);
            buf.Append(g_1003afdc);
            EndLine();
        }
    }
    sym->base->flags &= ~0x20;
}
