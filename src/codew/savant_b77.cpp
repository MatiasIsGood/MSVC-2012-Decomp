// Three unrelated functions kept in one batch file:
//   WvmEmitEITRecord     (codew.obj)
//   MscUpdateMnUnmRatio  (misc.obj)
//   LinSetLinenum        (vlines.obj)
#include <intrin.h>
#include "vlines.h"

// ---------------------------------------------------------------------------
// WvmEmitEITRecord (codew.obj): writes one exception record into a DATABUF.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x36];
    long usageFlags;                                // +0x36
    char field_3a;
    unsigned flags_3b;                              // +0x3b
};
#pragma pack(pop)
struct DATABUF {
    void Write(const char *p, unsigned n);
    void Fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type);
};
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> pob_outputsymbol;

// The p2symtab-accessors body. noinline keeps it a call; the whole-program link
// learns from it that the call keeps ecx.
__declspec(noinline) unsigned long __fastcall SSMarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->usageFlags, 0);
}
