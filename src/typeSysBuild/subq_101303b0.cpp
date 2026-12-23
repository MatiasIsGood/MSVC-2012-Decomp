// @ 0x101303b0 open 23% inline: only the LF field-list loop skeleton, the TRReader SkipString/SkipPadding/ReadUnsigned calls and the virtual GetTypeRecord read are reconstructed; the _Hash::lower_bound lookups, Type1DerivesType2/AppendBaseType/AppendDerivedType chains, the 0x1404 recursion and most case targets are missing
// TypeSystem::LookupContext::ProcessFieldList from typeSysBuild.obj: walks the
// members of an LF_FIELDLIST record and feeds the base/derived/field lists.
#include "type_builder.h"

struct tagRICHTYPE {
    unsigned short leaf;    // 0x00
    char field_2[0x10];
};

namespace TypeSystem {

class TRP {
public:
    char field_0[4];
    virtual const unsigned short *GetTypeRecord(unsigned id, int *size);
};

class LookupContext {
public:
    void *field_0;          // 0x00: type map
    char field_4[4];
    TRP *trp;               // 0x08
private:
    void ProcessFieldList(unsigned off, tagRICHTYPE *type);

    void AppendField(tagRICHTYPE *type, tagRICHTYPE *item);
    void AppendBaseType(tagRICHTYPE *type, tagRICHTYPE *base);
    void AppendDerivedType(tagRICHTYPE *type, tagRICHTYPE *item);
};

int Type1DerivesType2(tagRICHTYPE *t1, tagRICHTYPE *t2, int shallow);

void LookupContext::ProcessFieldList(unsigned off, tagRICHTYPE *type)
{
    if (!off)
        return;
    int size;
    unsigned char *base = (unsigned char *)this->trp->GetTypeRecord(off, &size);
    unsigned char *end = base + size;
    TRReader reader;
    reader.start = (const char *)base;
    reader.end = (const char *)end;
    unsigned char *p = base + 2;
    while (p < end) {
        unsigned short leaf = *(unsigned short *)p;
        if (leaf > 0x150d) {
            if (leaf == 0x150e || leaf == 0x150f || leaf == 0x1510) {
                p += 4;
                continue;
            }
            unsigned opts = (*(unsigned short *)(p + 2) >> 2) & 7;
            p += 8;
            if (opts != 6 && opts != 4) {
                reader.cursor = (const char *)p;
                reader.SkipString();
                reader.SkipPadding();
                p = (unsigned char *)reader.cursor;
            }
            continue;
        }
        if (leaf == 0x1400 || leaf == 0x1409) {
            p += 8;
            reader.cursor = (const char *)p;
            reader.ReadUnsigned();
            p = (unsigned char *)reader.cursor;
            continue;
        }
        if (leaf == 0x1402) {
            p += 8;
            reader.cursor = (const char *)p;
            reader.SkipString();
            p = (unsigned char *)reader.cursor;
            continue;
        }
        p += 8;
    }
}

} // namespace TypeSystem
