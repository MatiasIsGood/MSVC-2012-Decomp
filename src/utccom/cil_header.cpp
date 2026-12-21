// build: /GS
#include <stdio.h>
struct ClassId { unsigned long words[4]; };
struct CilObjHeader {
    unsigned short sig1, sig2, version, machine;
    unsigned long timestamp;
    ClassId classId;
    unsigned long dataSize, flags, metadataSize, metadataOffset;
};
extern const ClassId g_10006858;
unsigned long UtcCOMGetCilObjHeaderSize(char *);
__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x101a9600 open 92% schedule: layout 0,1,2,4,5,3 with shrinkwrap off, t175 in esi and speed off leaves inc ecx and pop esi swapped; hold 0 13 < 12 is refused because 13 depends on 12
void UtcCOMWriteCilObjHeader(FILE *file, unsigned long timestamp, unsigned long flags,
    unsigned long metadataSize, unsigned long metadataOffset)
{
    CilObjHeader header;
    header.sig1 = 0;
    header.sig2 = 0xffff;
    header.version = 2;
    if (!flags)
        header.version = 1;
    header.machine = 0x8664;
    header.timestamp = timestamp;
    header.flags = flags;
    unsigned long size = UtcCOMGetCilObjHeaderSize((char *)&header);
    header.metadataSize = metadataSize;
    header.metadataOffset = metadataOffset + size;
    header.classId = g_10006858;
    if (fseek(file, 0, SEEK_END))
        fatal(0x25, "");
    header.dataSize = ftell(file) - size;
    if (fseek(file, 0, SEEK_SET))
        fatal(0x25, "");
    fwrite(&header, 1, size, file);
}
