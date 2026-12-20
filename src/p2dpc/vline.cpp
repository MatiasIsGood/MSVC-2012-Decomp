#include "p2dpc.h"

struct tagFILELIST {
    int pad[2];
    int filename;   // 0x8
    int zero;       // 0xc
};

struct tagFUNC {
    char field_0[0x48];
    unsigned long firstLine;   // 0x48
};

unsigned long __fastcall LinSetFilename(tagFILELIST *);
unsigned long __fastcall LinSetLinenum(unsigned long);

int __fastcall sub_102342d0();

extern "C" int __tls_index;
extern __declspec(thread) unsigned long tls_dcb0, tls_dcbc;
extern __declspec(thread) tagFUNC *tls_dccc;

// @ 0x10236ef0 open 81% schedule: TLS reads are ordered fs:[0x2c] then __tls_index in the original, reversed here; the limit compare also uses a register constant.
void __fastcall SetVLineToDPCallSite()
{
    void *mod = (void *)sub_102342d0();
    unsigned short *name = ((callStubInfo *)mod)->GetModuleName();
    tagFILELIST fl;
    fl.filename = (int)name;
    fl.zero = 0;
    LinSetFilename(&fl);
    tls_dcb0 = LinSetLinenum((unsigned long)*(int *)((char *)sub_102342d0() + 8));
    unsigned long delta = tls_dcb0 - tls_dccc->firstLine;
    tls_dcbc = (unsigned short)(delta > 0xffff ? 0xffff : delta);
}
