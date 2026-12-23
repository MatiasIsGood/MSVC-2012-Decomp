// @ 0x10131dc0 open 90%
// TypeSystem::WalkFieldList<TIDependencyVisitor> from typeSysBuild.obj: walks the
// subrecords of a CodeView field list, skipping the ones that carry no type index
// and handing every type-bearing record to the dependency walker.
struct lfFieldList;
struct lfEasy {
    unsigned short leaf;   // +0
    unsigned short attrs;  // +2
    unsigned long field_4; // +4
};

namespace TypeSystem {

class TRReader {
public:
    const char *start;
    const char *end;
    const char *cursor;
    __forceinline int IsAtEndOfFile() { return cursor >= end; }
    void SkipString();
    __forceinline void SkipPadding()
    {
        if (!IsAtEndOfFile()) {
            unsigned char leaf = *cursor;
            if (leaf >= 0xf0 && leaf <= 0xff)
                cursor += leaf - 0xf0;
        }
    }
    unsigned __int64 ReadUnsigned();
};

class TRP;
class TransitiveClosure;

class TIDependencyVisitor {
public:
    unsigned long field_0;      // +0
    TransitiveClosure *field_4;  // +4
};

class TRP {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
    virtual void Begin() = 0;
    virtual void slot_8() = 0;
    virtual void End() = 0;
    int field_4;
    void *indices;
    int field_c;
};

template<typename T, typename V> void WalkDependenciesOfTypeRecord(T *, V &);
void SkipVirtualBaseClassLeaf(TRReader *);

extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

template<class _Visitor>
void WalkFieldList(const lfFieldList *list, int size, TRP *trp, _Visitor &visitor)
{
    TRReader reader;
    reader.start = (const char *)list;
    reader.end = (const char *)list + size;
    reader.cursor = (const char *)list + 2;
    visitor.field_0 += 2;
    while (!reader.IsAtEndOfFile()) {
        const lfEasy *record = (const lfEasy *)reader.cursor;
        if (record->leaf == 0x1404) { // index into the next field list
            int nextSize;
            const lfFieldList *next = (const lfFieldList *)trp->GetTypeRecord(record->field_4, &nextSize);
            WalkFieldList(next, nextSize, trp, visitor);
            reader.cursor += 8;
            continue;
        }
        int leaf = record->leaf;
        if (leaf > 0x150e) { // method-like records end in a name
            if (leaf == 0x150f) { // method
                reader.cursor += 8;
                reader.SkipString();
            } else if (leaf == 0x1510) { // nest type: name only, no dependency
                reader.cursor += 8;
                reader.cursor += strlen(reader.cursor) + 1;
            } else { // one method
                reader.cursor += 8;
                unsigned mprop = (record->attrs >> 2) & 7;
                switch (mprop) {
                case 4:
                case 6:
                    reader.cursor += 4;
                }
                reader.cursor += strlen(reader.cursor) + 1;
            }
        } else if (leaf == 0x150e) { // static member
            reader.cursor += 8;
            reader.SkipString();
        } else if (leaf == 0x1400) { // base class
            reader.cursor += 8;
            reader.ReadUnsigned();
        } else if (leaf <= 0x1402) { // virtual base class
            SkipVirtualBaseClassLeaf(&reader);
        } else {
            reader.cursor += 8;
            if (leaf != 0x1409) { // vfunctable has no name
                reader.ReadUnsigned();
                reader.SkipString();
            }
        }
        reader.SkipPadding();
        if (record->leaf != 0x1510)
            WalkDependenciesOfTypeRecord(record, visitor);
        visitor.field_0 += (unsigned long)(reader.cursor - (const char *)record);
    }
}

template void WalkFieldList(const lfFieldList *, int, TRP *, TIDependencyVisitor &);

} // namespace TypeSystem
