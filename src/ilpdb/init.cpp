// Opening the IL PDB.
// build: ltcg /GS /Zc:wchar_t-
struct tagILPDB {
    void *handle;
    unsigned short *name;
};
void *p2malloc(unsigned);
__declspec(noreturn) void __cdecl fatal(int, ...);
extern "C" __declspec(dllimport) int __cdecl PDBOpen2W(const unsigned short *, const unsigned short *,
    unsigned *, unsigned short *, unsigned, void *);

// @ 0x101eddf0 forced 0,1,2,3,4,5; frame align pad
tagILPDB *__fastcall InitializePDB(unsigned short *path, unsigned short *name)
{
    tagILPDB *pdb = (tagILPDB *)p2malloc(sizeof(tagILPDB));
    unsigned short buf[0x400];
    unsigned int code;
    pdb->name = path;
    if (PDBOpen2W(path, L"w", &code, buf, 0x400, pdb) == 0) {
        if (code == 11)
            fatal(0x12d, path);
        fatal(0x12c, path);
    }
    return pdb;
}
