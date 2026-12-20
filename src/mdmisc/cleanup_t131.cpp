// Machine-dependent initialisation and shutdown of the compiler's clean-up list.
#include "tuple.h"

struct tagSYMTAB;
struct tagSYMBOL;
enum tagMEMPOOL { tagMEMPOOL_8 = 8 };

tagSYMBOL *__fastcall newnametabwithname(char *, tagSYMTAB *, unsigned, long,
                                         unsigned short, tagMEMPOOL, int,
                                         unsigned long, unsigned char, int, int);
extern tagSYMTAB Symtab0;
extern int g_103fa808;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> ImageBaseSsr;

struct MdmTlsState {
    char pad_0[0x11968];
    void *cleanupList;              // 0x11968
};
extern __declspec(thread) MdmTlsState tls_0;

void __fastcall MdmEndClean();

void __fastcall MdmInitClean();

// @ 0x1019ce10 forced frame align on
void __fastcall MdmCreateImageBase()
{
    ImageBaseSsr.value = newnametabwithname("__ImageBase", &Symtab0, 7, 0, 2,
                                           (tagMEMPOOL)4, 2, 0, 0, 1, 0);
}
