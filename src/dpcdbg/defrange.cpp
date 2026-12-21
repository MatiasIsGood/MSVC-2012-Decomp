struct tagSYMBOL;
struct DEFRANGESYMHLSL {
    unsigned short length, kind;
    unsigned char header[8];
    unsigned char data[1];
};
namespace CPPCollectionClasses {
template<int Pool> class PooledMemoryAllocator;
template<class T, int N, class A> struct Array {
    void Append(const T buffer[], unsigned);
};
}
namespace DebugInfoClasses {
class CDPCDbgInfoGenerator;
class DebugSSubsection {
    friend class CDPCDbgInfoGenerator;
    unsigned field_0;
    CPPCollectionClasses::Array<unsigned char, 1024, CPPCollectionClasses::PooledMemoryAllocator<0> > bytes;
protected:
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};
class DPCDebugSSymbols {
public:
    void UpdateOffset();
};
struct Writer {
    int field_0;
    DebugSSubsection section;
};
class CDPCDbgInfoGenerator {
    int field_0;
    Writer *writer;
    char field_8[12];
    tagSYMBOL **symbol;
    char field_18[0x28];
    DPCDebugSSymbols *symbols;
protected:
    void GenerateDefrangeSym(unsigned short, const DEFRANGESYMHLSL *);
};

// @ 0x1023eb90 forced frame align pad
void CDPCDbgInfoGenerator::GenerateDefrangeSym(unsigned short kind, const DEFRANGESYMHLSL *record)
{
    writer->section.bytes.Append((const unsigned char *)&record->length, 2);
    writer->section.bytes.Append((const unsigned char *)&kind, 2);
    writer->section.bytes.Append(record->header, sizeof(record->header));
    writer->section.GenerateReloc(0, *symbol, 0);
    writer->section.bytes.Append(record->data, record->length - 10);
    symbols->UpdateOffset();
}
}
