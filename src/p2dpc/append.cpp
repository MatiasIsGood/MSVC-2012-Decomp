#include "p2dpc.h"

// @ 0x10226a70 forced frame align pad
template <class T>
void __thiscall DPCCodeEmitter::TextBuffer::Append(T v)
{
    std::streampos oldPos = streamObj.tellp();
    streamObj << v;
    int delta = (int)(streamObj.tellp() - oldPos);
    int saved = field_b0;
    field_b8 += delta;
    field_b4 = saved;
    field_bc = field_b8 - 1;
}

template void __thiscall DPCCodeEmitter::TextBuffer::Append<unsigned long>(unsigned long v);
