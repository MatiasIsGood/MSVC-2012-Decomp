// build: /EHs-c-
#include "pool.h"
#include <sstream>

struct tagFUNC;
struct Context {
    char pad[0x64];
    unsigned char guid[16];
};
extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(void *);
extern "C" Context *sub_102342d0();
extern "C" void sub_1022c6f0(tagFUNC *, const char *);
enum tagMEMPOOL { Scratch = 8 };
void freemem(tagMEMPOOL);

class DPCCodeEmitter {
public:
    class TextBuffer {
        std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> > stream;
    public:
        const char *GetCString();
    };
    DPCCodeEmitter(tagFUNC *);
    virtual void GenFuncHeader();
    void CollectControlFlowInformation();
    void GenFunc();
    char field_8[0x10];
    TextBuffer buf;
    char tail[0x108 - 0x18 - sizeof(TextBuffer)];
};

class HLSLEmitter : public DPCCodeEmitter {
public:
    HLSLEmitter(tagFUNC *func) : DPCCodeEmitter(func) {}
    virtual void GenFuncHeader();
};

// @ 0x1022d130 forced frame align on
void EmitHLSL(tagFUNC *func)
{
    CoCreateGuid(sub_102342d0()->guid);
    HLSLEmitter emitter(func);
    emitter.CollectControlFlowInformation();
    emitter.GenFuncHeader();
    emitter.GenFunc();
    sub_1022c6f0(func, emitter.buf.GetCString());
    freemem(Scratch);
}
