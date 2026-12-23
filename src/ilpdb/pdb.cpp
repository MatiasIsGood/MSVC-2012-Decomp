// Reading IL out of a PDB stream.
// build: ltcg
#include "ilpdb.h"

// @ 0x101edd70 open 92% layout: with fatal declared noreturn in ilpdb.h, as in error/er.h, every instruction is there and only the place of the shared call of fatal differs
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
