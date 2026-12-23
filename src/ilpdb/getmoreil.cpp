// Reads a named stream of the IL database into new memory.
struct PDB;
struct Stream;
struct tagILPDB { PDB *pdb; char *name; };
extern "C" {
__declspec(dllimport) int __cdecl PDBOpenStream(PDB *pdb, const char *name, Stream **stream);
__declspec(dllimport) long __cdecl StreamQueryCb(Stream *stream);
__declspec(dllimport) int __cdecl StreamRead(Stream *stream, long offset, void *data, long *size);
__declspec(dllimport) int __cdecl StreamRelease(Stream *stream);
}
__declspec(noreturn) void __cdecl fatal(int number, ...);
void *p2malloc(unsigned size);
// @ 0x101edd70 forced 0,1,2,3,4,5,6
char *GetMoreIL(tagILPDB *pdb, char *name, unsigned *size)
{
    Stream *stream;
    if (!PDBOpenStream(pdb->pdb, name, &stream))
        fatal(0x12c, pdb->name);
    long bytes = StreamQueryCb(stream);
    char *data = bytes > 0 ? (char *)p2malloc(bytes) : 0;
    long read = bytes;
    if (!StreamRead(stream, 0, data, &read))
        fatal(0x12c, pdb->name);
    StreamRelease(stream);
    *size = bytes;
    return data;
}
