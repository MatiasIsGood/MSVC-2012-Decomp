// build: /GS /Zc:wchar_t-
// IMetaExeReadInit (imeta.obj): opens the metadata of an image and, if there is one, its symbol file.
#include "metadata.h"

#pragma pack(push, 1)
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
#pragma pack(pop)
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const _GUID &classId, IUnknownBase *outer,
                                                                 unsigned long context, const _GUID &iid, void **out);
extern "C" const _GUID _GUID_0a29ff9e_7f9c_4437_8b11_f424491e3931;    // the class of the symbol binder
extern "C" const _GUID _GUID_aa544d42_28cb_11d3_bd22_0000f80849bd;    // ISymUnmanagedBinder
extern "C" const _GUID IID_IMetaDataAssemblyImport;
void IMetaInit();
void IMetaOpenScope(tagCILMETASCOPE *, char *data, unsigned size);

// @ 0x101ef650 forced 0,1,2,3,4,5,6,7,8,9; frame align pad
void IMetaExeReadInit(tagCILMETASCOPE *scope, unsigned short *fileName, void *data, unsigned long size)
{
    scope->flags |= 1;
    IMetaInit();
    IMetaOpenScope(scope, (char *)data, size);
    ISymUnmanagedBinder *binder;
    if (CoCreateInstance(_GUID_0a29ff9e_7f9c_4437_8b11_f424491e3931, 0, 1,
                         _GUID_aa544d42_28cb_11d3_bd22_0000f80849bd, (void **)&binder) < 0)
        fatal(353);
    if (binder->GetReaderForFile(scope->import, fileName, 0, &scope->symbolReader) < 0) {
        if (scope->symbolReader) {
            scope->symbolReader->Release();
            scope->symbolReader = 0;
        }
    }
    binder->Release();
    VERIFY_AT(0xe4a, scope->import->QueryInterface(IID_IMetaDataAssemblyImport,
                                                        (void **)&scope->assemblyImport) >= 0);
    unsigned assembly;
    if (scope->assemblyImport->GetAssemblyFromScope(&assembly) >= 0)
        fatal(308, fileName);
}
