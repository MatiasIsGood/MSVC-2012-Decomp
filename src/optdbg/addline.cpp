// Records the next line of an inlined function, encoding the one before it.
namespace CodeViewInfo {
unsigned __fastcall EncodeSignedInt32(int value);
class BinaryAnnotation {
public:
    void AddLine(unsigned long line, unsigned long offset, unsigned long end);
private:
    void EncodeOneLine(bool contiguous);
    void Encode(unsigned long value);
public:
    unsigned state;
    unsigned long line;
    unsigned long offset;
    unsigned long end;
    int field_10;
    unsigned long prevLine;
    unsigned long prevOffset;
    unsigned long field_1c;
};
}
namespace CodeViewInfo {
// @ 0x101daf00 forced 0,1,3,4,5,2; frame align pad; counts entry=160 fill; speed off
void BinaryAnnotation::AddLine(unsigned long line, unsigned long offset, unsigned long end)
{
    if (state == 0)
        state = 1;
    else if (state == 2) {
        state = 1;
        Encode(2);
        Encode(field_1c);
    } else {
        EncodeOneLine(this->end == offset);
        prevLine = this->line;
        prevOffset = this->offset;
    }
    this->line = line;
    this->offset = offset;
    this->end = end;
}
}
