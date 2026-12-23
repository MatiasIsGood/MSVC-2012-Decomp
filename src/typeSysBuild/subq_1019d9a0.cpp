// build: /Zc:wchar_t-
// @ 0x1019d9a0 open 86%
// TypeSystem::LookupContext::GetTypeName(unsigned) from typeSysBuild.obj: reads a CodeView
// record's name through a TRReader, recursing for the 0x1002 (type reference) leaf.
#include "type_builder.h"
#include "pool.h"

#pragma intrinsic(wcslen)
extern const unsigned short g_1002aaf8[];

namespace TypeSystem {
struct lfEasy;
class RecordProvider {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
};
class LookupContext {
    char field_0[8];
    RecordProvider *records;        // 0x08
    unsigned short *GetTypeName(unsigned);
};
}

unsigned short *TypeSystem::LookupContext::GetTypeName(unsigned id)
{
    int size;
    const unsigned char *data = (const unsigned char *)records->GetTypeRecord(id, &size);
    TRReader reader;
    reader.start = (const char *)data;
    reader.end = (const char *)data + size;
    unsigned tag = *(const unsigned short *)data;
    reader.cursor = (const char *)data;
    if (tag == 0x1002) {
        unsigned short *name = GetTypeName(*(const unsigned *)(data + 0xa));
        unsigned length = (unsigned)wcslen(name) + 4;
        unsigned short *text = (unsigned short *)getmem(0x26, length * 2);
        wcscpy_s(text, length, name);
        wcscat_s(text, length, g_1002aaf8);
        return text;
    }
    reader.cursor = (const char *)data + (tag > 0x1505 ? 0xa : 0x12);
    reader.ReadUnsigned();
    return reader.ReadString();
}
