// The value hash table of hash.obj: entering keys as locals or assertions.
#include "tuple.h"

struct tagSYM;

tagSYM *__fastcall HshEnterAssertion(unsigned long key, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterLocal(unsigned long key, TupleType type);
void __cdecl HshMakeSrcList(unsigned count, ...);

// @ 0x100cf2e0 open 90% frame: the original reserves a dword with push ecx/pop ecx from the whole-program link (c2 reports the frame already 8-aligned, so the pad cannot be reproduced from source); regalloc: c2 does not re-emit the original's push of the b argument ([ebp+0xc]) before HshMakeSrcList/HshEnterAssertion; two separate range compares (jae/ja) now match the original's profile-split blocks instead of the combined lea/cmp/ja test.
tagSYM *__fastcall HshEnter(unsigned long key, TupleType type, Tuple *a, Tuple *b)
{
    if ((unsigned)key < 0x53f) {
        HshMakeSrcList(2, a, b);
        return HshEnterLocal(key, type);
    }
    if ((unsigned)key > 0x544) {
        HshMakeSrcList(2, a, b);
        return HshEnterLocal(key, type);
    }
    return HshEnterAssertion(key, type, a, b);
}
