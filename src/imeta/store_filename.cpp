// build: /GS /Zc:wchar_t-
#include <wchar.h>
struct SymbolWriter {
    struct Methods {
        void *field_0[16];
        long (__stdcall *GetSymbolStoreFileName)(SymbolWriter *, unsigned long, unsigned long *, wchar_t *);
    } *methods;
};
struct tagCILMETASCOPE {
    char field_0[0x28];
    SymbolWriter *writer;
};

// @ 0x10194990 forced 0,5,6/1,2,3,4
int IMetaGetSymbolStoreFileName(tagCILMETASCOPE *scope, unsigned short *dest, unsigned long *size)
{
    wchar_t path[260];
    unsigned long length;
    SymbolWriter *writer = scope->writer;
    if (!writer || writer->methods->GetSymbolStoreFileName(writer, 260, &length, path) < 0) {
        *size = 0;
        return 0;
    }
    if (dest)
        wcsncpy_s(dest, length, path, _TRUNCATE);
    *size = length;
    return 1;
}
