// IL PDB reader: opens a PDB stream and reads functions out of it.
#pragma once

void *__fastcall p2malloc(unsigned int size);
__declspec(noreturn) void __cdecl fatal(int code, ...);

extern "C" {
    __declspec(dllimport) int __cdecl PDBOpen2W(const unsigned short *path, const unsigned short *name,
                          unsigned int *code, unsigned short *buf, unsigned int count, void *pdb);
    __declspec(dllimport) int __cdecl PDBOpenStream(void *handle, char *buf, void **stream);
    __declspec(dllimport) unsigned int __cdecl StreamQueryCb(void *stream);
    __declspec(dllimport) int __cdecl StreamRead(void *stream, unsigned int pos, char *buf, unsigned int *len);
    __declspec(dllimport) int __cdecl StreamRelease(void *stream);
}

struct tagILPDB {
    void *handle;                               // +0
    void *name;                                 // +4
};

tagILPDB *__fastcall InitializePDB(unsigned short *path, unsigned short *name);
char *__fastcall GetMoreIL(tagILPDB *pdb, char *buf, unsigned int *size);
