#include "p2dpc.h"

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned, const char *, int, unsigned short *, int);

template <int N, class T> T *__fastcall AllocateArray(unsigned n);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x102341d0 forced frame align pad; reg c al
unsigned short *__thiscall callStubInfo::GetModuleName()
{
    if (!moduleNameWide) {
        int len = MultiByteToWideChar(0xfde9, 0, moduleName, -1, 0, 0);
        unsigned short *buf = AllocateArray<0, unsigned short>(len);
        const char *start = moduleName + 1;
        const char *p = moduleName;
        char c;
        do {
            c = *p++;
        } while (c);
        _ReadWriteBarrier(); // Reload the module name after measuring it.
        MultiByteToWideChar(0xfde9, 0, moduleName, (int)(p - start), buf, len);
        moduleNameWide = buf;
    }
    return moduleNameWide;
}
