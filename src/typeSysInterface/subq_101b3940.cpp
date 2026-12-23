// @ 0x101b3940 open 77% layout: the original is profile-split (272 of 299 bytes cold); /Oi reproduces the inlined strcmp and the loop blocks, but the hot stub (frame 0x14 with pad, early ebx push) and the cold block order still differ
// build: /Oi
// Reading the devirtualization parameters (typeSysInterface.obj).
#define WIN32_LEAN_AND_MEAN
#include <stdio.h>
#include <string.h>

struct _iobuf;
struct tagBV;
struct tagRICHTYPE {
    unsigned id;                   // 0x00: the bit index in the closeness exceptions
};

extern "C" __declspec(dllimport) struct _iobuf *__cdecl _fsopen(const char *, const char *, int);
extern "C" __declspec(dllimport) int __cdecl printf(const char *, ...);
extern "C" __declspec(dllimport) int __cdecl fclose(struct _iobuf *);
extern "C" __declspec(dllimport) int __cdecl fscanf_s(struct _iobuf *, const char *, ...);
extern "C" __declspec(dllimport) int __cdecl wprintf(const wchar_t *, ...);

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};

namespace TypeSystem {
    extern AccessControlled<char, ValidateNoWorkerWrite> devirtParamFileName[260];
    extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
    extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;
    extern char g_103faa00[];
    tagRICHTYPE *__fastcall GetTypeWithId(unsigned);
    char *__fastcall GetTypeName(tagRICHTYPE *);
    void __fastcall ReadDevirtualizationParametersFromFile();
}
void __fastcall SbvSetBit(tagBV *, unsigned long);

// Reads records "id a b c len" followed by a name of len characters; a type
// whose name matches is added to the closeness exceptions.
void __fastcall TypeSystem::ReadDevirtualizationParametersFromFile()
{
    if (!devirtParamFileName[0].value)
        return;
    char *path = (char *)devirtParamFileName;
    struct _iobuf *file = _fsopen(path, "r", 0x20);
    if (!file) {
        printf("Devirtualization parameter file '%s' not opened.\n", path);
        return;
    }
    if (fTypesAreClosedByDefault.value) {
        unsigned id, field_10, field_c, length;
        int n;
        for (;;) {
            n = fscanf_s(file, "%u %u %u %u", &id, &field_10, &field_c, &length);
            if (n == -1) {
                wprintf(L"Reading error in '%s'.\n", (wchar_t *)path);
                break;
            }
            if (n != 4) {
                wprintf(L"Reading error in '%s'\n", (wchar_t *)path);
                break;
            }
            n = fscanf_s(file, "%s", g_103faa00, length + 1);
            if (n == -1 || n != 1)
                break;
            tagRICHTYPE *type = GetTypeWithId(id);
            if (type) {
                char *name = GetTypeName(type);
                if (name && strcmp(name, g_103faa00) == 0)
                    SbvSetBit(closenessExceptions.value, type->id);
            }
        }
    }
    fclose(file);
}
