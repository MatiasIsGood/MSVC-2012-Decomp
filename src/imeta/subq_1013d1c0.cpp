// @ 0x1013d1c0 open 94% layout: all code inline here vs the profiled original's 73-byte cold switch piece; prove_layout cannot map the blocks
// IMetaResolveTypeRefImport from imeta.obj (also in the 2005 compiler, imeta.c 10b62a00):
// resolve a TypeRef token to its scope and typedef.
#include <utility>

struct tagCILMETASCOPE {
    char field_0[0x18];
    void *import;                       // 0x18
};

struct MetaImportVtbl {
    void *field_0[14];
    int (__stdcall *GetTypeRefProps)(void *, unsigned, unsigned *, unsigned short *, unsigned, unsigned *);
};

extern "C" char *getmem(unsigned pool, unsigned size);
unsigned IMetaFindTypeDefByName(tagCILMETASCOPE *, const unsigned short *, unsigned, int *);
tagCILMETASCOPE *IMetaFindAssemblyByToken(unsigned);
tagCILMETASCOPE *IMetaFindAssemblyByName(const unsigned short *, unsigned);
tagCILMETASCOPE *IMetaFindAssemblyByWeakName(unsigned short *, unsigned);
unsigned short *IMetaGetStrongAssemblyName(tagCILMETASCOPE *, unsigned, int);
unsigned short *IMetaGetModuleRefName(tagCILMETASCOPE *, unsigned, int);
int __fastcall IMetaResolveTypeRefImport(tagCILMETASCOPE *, unsigned, unsigned short **,
    tagCILMETASCOPE **, unsigned short **, int *, unsigned *);

int __fastcall IMetaResolveTypeRefImport(tagCILMETASCOPE *scope, unsigned token, unsigned short **pName,
    tagCILMETASCOPE **pScope, unsigned short **pOwner, int *pIdx, unsigned *pTd)
{
    unsigned short *name;
    unsigned resScope;
    unsigned cch;
    tagCILMETASCOPE *found;
    int ret = 0;
    void *imp = scope->import;

    (*(MetaImportVtbl **)imp)->GetTypeRefProps(imp, token, &resScope, 0, 0, &cch);
    name = (unsigned short *)getmem(4, (cch + 1) * 2);
    *pName = name;
    (*(MetaImportVtbl **)imp)->GetTypeRefProps(imp, token, 0, name, cch + 1, 0);
    *pOwner = 0;
    *pScope = 0;
    switch (resScope & 0xff000000) {
    case 0:                                 // this module
    case 0x20000000:                        // this assembly
        *pScope = scope;
        break;
    case 0x1a000000:                        // ModuleRef
        found = IMetaFindAssemblyByToken(resScope);
        *pScope = found;
        if (found == 0) {
            *pOwner = IMetaGetModuleRefName(scope, resScope, 0);
            *pScope = IMetaFindAssemblyByName(*pOwner, resScope);
        }
        break;
    case 0x01000000:                        // nested TypeRef
        IMetaResolveTypeRefImport(scope, resScope, pName, pScope, pOwner, pIdx, &resScope);
        break;
    default:                                // AssemblyRef
        found = IMetaFindAssemblyByToken(resScope);
        *pScope = found;
        if (found == 0) {
            *pOwner = IMetaGetStrongAssemblyName(scope, resScope, 0);
            *pScope = IMetaFindAssemblyByName(*pOwner, resScope);
            if (*pScope == 0) {
                *pScope = IMetaFindAssemblyByWeakName(*pOwner, resScope);
                if (*pScope == 0) {
                    *pScope = scope;
                    *pTd = IMetaFindTypeDefByName(scope, name, resScope, pIdx);
                    return (*pTd != 0);
                }
            }
        }
        break;
    }
    if (*pScope != 0) {
        *pTd = IMetaFindTypeDefByName(*pScope, name, resScope, pIdx);
        ret = 1;
    }
    return (ret);
}



