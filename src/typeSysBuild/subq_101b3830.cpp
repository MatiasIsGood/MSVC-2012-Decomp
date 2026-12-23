// build: /GS
// @ 0x101b3830 open 84%
// TypeSystem::PdbTRP::TryOpen(unsigned short *, _GUID, unsigned int) from typeSysBuild.obj:
// open a PDB with PDBOpenValidate4, allocate the PdbTRP wrapper, hand it the PDB and query
// its type interface, or return 0 / die with io_fatal.
// partial: the nine PDBOpenValidate4 arguments are declared generically, not yet identified.
struct _GUID {
    unsigned long Data1;
    unsigned short Data2, Data3;
    unsigned char Data4[8];
};
struct PdbBase {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual long QueryInterface(const _GUID &, void **);
};
struct Pdb : PdbBase {
    virtual int Close();
};
namespace TypeSystem {
class PdbTRP {
    virtual void slot();
    char field_4[0x10];
    Pdb *pdb;                                // 0x14
    void *types;                             // 0x18
public:
    static PdbTRP *__fastcall TryOpen(unsigned short *, _GUID, unsigned int);
};
}
extern "C" void __fastcall io_fatal(unsigned code, unsigned short *msg, unsigned short *file);
extern "C" __declspec(dllimport) Pdb *__cdecl PDBOpenValidate4(unsigned short *, unsigned short *, const _GUID *,
    const _GUID *, unsigned, void *, void *, unsigned char *, unsigned long *);
extern unsigned short *g_10019448;
extern unsigned short *g_10019444;
extern unsigned short *g_1002ab00;
namespace TypeSystem {
PdbTRP *AllocatePdbTRP();
}

TypeSystem::PdbTRP *TypeSystem::PdbTRP::TryOpen(unsigned short *path, _GUID guid, unsigned int flags)
{
    _GUID copy = guid;
    unsigned long error = 0;
    void *interfacePtr = 0;
    Pdb *pdb = PDBOpenValidate4(path, g_10019448, &copy, 0, flags, &interfacePtr, 0, 0, &error);
    if (pdb == 0)
        return 0;
    PdbTRP *result = TypeSystem::AllocatePdbTRP();
    result->pdb = pdb;
    void *types = 0;
    if (result->pdb->QueryInterface(*(const _GUID *)&g_10019444, &types) != 0)
        io_fatal(0x53, g_1002ab00, path);
    result->types = types;
    return result;
}
