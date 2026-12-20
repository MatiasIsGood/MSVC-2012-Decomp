#include "p2dpc.h"

// @ 0x10226b40 exact
template <class T>
void __thiscall DPCCodeEmitter::TextBuffer::Append(T v)
{
    std::streampos oldPos = streamObj.tellp();
    streamObj << v;
    int delta = (int)((std::streamoff)streamObj.tellp() - (std::streamoff)oldPos);
    int saved = field_b0;
    field_b8 += delta;
    field_b4 = saved;
    field_bc = field_b8 - 1;
}

template void __thiscall DPCCodeEmitter::TextBuffer::Append<__int64>(__int64 v);
