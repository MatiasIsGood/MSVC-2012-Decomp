// Reading IL out of a PDB stream.
// build: ltcg
#include "ilpdb.h"

__declspec(noreturn) void __cdecl fatal(int code, ...);

// @ 0x101edd70 open 92% layout: every instruction is there; the original has the shared call of fatal after the first test, this build at the end
char *__fastcall GetMoreIL(tagILPDB *pdb, char *buf, unsigned int *size)
{
    void *stream;
    if (!PDBOpenStream(pdb->handle, buf, &stream))
        fatal(0x12c, pdb->name);
    int cb = StreamQueryCb(stream);
    char *data;
    if (cb > 0)
        data = (char *)p2malloc(cb);
    else
        data = 0;
    int read = cb;
    if (!StreamRead(stream, 0, data, (unsigned int *)&read))
        fatal(0x12c, pdb->name);
    StreamRelease(stream);
    *size = cb;
    return data;
}
