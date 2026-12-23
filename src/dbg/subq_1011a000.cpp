// @ 0x1011a000 open 51% partial: only the record head is reconstructed so far
// DebugSSymbols::db_procinfo(tagSYMBOL *) from dbg.obj (also in the 2005 compiler, dbg.c 10b1f210):
// the tail of a procedure record: type, offset+segment (relocated), flags.
// Declared by hand like db_procstart.cpp; the 2012 body has a symbol-chain loop
// (get_ipIsNoReturn) that the 2005 source does not have and that is not decoded yet.
#include <utility>

struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;                  // 0x20
    char field_24[8];
    unsigned field_2c;                  // 0x2c
    unsigned char storage;              // 0x34
    char field_35[6];
    unsigned bits;                      // 0x3b
    char field_3f[0x1d];
    unsigned field_5c;                  // 0x5c
    char field_60[0x2a];
    unsigned char field_8a;
};

struct BottomUpInformation {
    bool sub_101094d0();                // get_ipIsNoReturn
};

struct tagFUNC {
    char field_0[0x34];
    unsigned char storage;              // 0x34
    char field_35[6];
    unsigned bits;                      // 0x3b
    char field_3f[0x19];
    void *funcInfo;                     // 0x58
    char field_5c[0x88];
    unsigned field_e4;                  // 0xe4
};

extern __declspec(thread) void *tls_dccc;
extern __declspec(thread) int tls_123f4;

struct SymbolBuffer {
    void AppendWord(unsigned short);
    void Append(const void *, unsigned, void **);
};

struct DebugSSubsection {
    void *field_0;                      // 0
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    virtual void field_0();             // vptr at 0
    DebugSSubsection subsection;        // 4
    SymbolBuffer buffer;                // 8
private:
    void db_procinfo(tagSYMBOL *);
};
}

static void AppendDWord(SymbolBuffer &_Buffer, unsigned long _Value)
{
    const unsigned short *words = (const unsigned short *)&_Value;
    _Buffer.AppendWord(words[0]);
    _Buffer.AppendWord(words[1]);
}

void DebugInfoClasses::DebugSSymbols::db_procinfo(tagSYMBOL *fn)
{
    unsigned char flags;

    AppendDWord(buffer, fn->field_2c);
    subsection.GenerateReloc(tls_123f4 == 0 ? 0 : 2, fn, 0);
    buffer.AppendWord(0);                // offset
    buffer.AppendWord(0);
    buffer.AppendWord(0);                // segment
    flags = 0;
    if (((tagFUNC *)tls_dccc)->field_e4 & 0x80000) {
        if (fn->field_5c & 0x800000)
            flags |= 0x40;
    }
    buffer.Append(&flags, 1, 0);
}

