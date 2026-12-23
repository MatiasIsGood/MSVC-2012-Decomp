// AddSubsection (dbg.obj): append a debug subsection to the V7 section writer, merging into the previous
// header when the type repeats. 2005 skeleton: MSVC-2005-Decomp/c2/dbg.c line 373 (10b1e140).

struct tagSYMBOL;

__declspec(noreturn) void assert(const unsigned short *, int);
extern const unsigned short g_100278d8[];

namespace CPPCollectionClasses {

class PoolAlloc0;

template<int N, class A>
class Buffer {
public:
    unsigned char *data;                            // 0
    char pad_4[N + 0xc];
    void Append(const void *, unsigned, int);
};

}

namespace DebugInfoClasses {

using CPPCollectionClasses::Buffer;
using CPPCollectionClasses::PoolAlloc0;

template<int N>
class SymbolBuffer : public Buffer<N, PoolAlloc0> {
public:
    unsigned count;                                 // N + 0x10
    __forceinline void AppendWord(unsigned short word)
    {
        const unsigned char *bytes = (const unsigned char *)&word;
        Buffer<N, PoolAlloc0>::Append(bytes, 1, 0);
        ++count;
        Buffer<N, PoolAlloc0>::Append(bytes + 1, 1, 0);
        ++count;
    }
    __forceinline void AppendDWord(unsigned long value)
    {
        const unsigned short *words = (const unsigned short *)&value;
        AppendWord(words[0]);
        AppendWord(words[1]);
    }
};

struct DebugSSectionWriter {
    tagSYMBOL *section;                             // 0
    SymbolBuffer<4096> bytes;                       // 4
    Buffer<1024, PoolAlloc0> relocations;            // 0x1018
    unsigned relocationCount;                       // 0x1428
};

struct RELOC {
    unsigned field_0;
    unsigned off;                                   // 4
    unsigned field_8;
    unsigned field_c;
};

class DebugSSubsection {
public:
    unsigned type;                                  // 0
    void *symData;                                  // 4
    char pad_8[0x40c];
    unsigned symSize;                               // 0x414
    void *relData;                                  // 0x418
    char pad_41c[0x10c];
    unsigned relCount;                              // 0x528
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;                        // 0x142c
    V7DebugSSectionWriter *next;                    // 0x1430
    unsigned long &LastSubsectionLength();
    void PadLastSubsection();
public:
    unsigned long AddSubsection(DebugSSubsection &);
};

// @ 0x10119d60 open 74% frame: the body is the 2005 AddSubsection (merge or start a subsection, then append the data and the relocations) and every Append call lines up; the original has the double-aligned frame (and esp,-8, 0x24) and 8 more bytes of locals, with self in esi and sub in ebx. Forcing frame:align=on gives 578 of the original's 580 bytes, but the frame is link-owned
unsigned long V7DebugSSectionWriter::AddSubsection(DebugSSubsection &sub)
{
    unsigned pos;
    unsigned i;
    if (sub.symSize == 0)
        return 0;
    pos = bytes.count;
    unsigned lastType = lastSubsection == ~0u ? 0xf0 : *(unsigned *)(bytes.data + lastSubsection);
    if (lastType == sub.type && sub.type != 0xf0 && sub.type != 0xf2 && sub.type != 0xf6) {
        LastSubsectionLength() += sub.symSize;
        bytes.Append(sub.symData, sub.symSize, 0);
        bytes.count += sub.symSize;
    } else {
        if (lastSubsection != ~0u && *(unsigned *)(bytes.data + lastSubsection) != 0xf0)
            PadLastSubsection();
        lastSubsection = bytes.count;
        pos = bytes.count + 8;
        if (pos & 3)
            assert(g_100278d8, 0x119);
        bytes.AppendDWord(sub.type);
        bytes.AppendDWord(sub.symSize);
        bytes.Append(sub.symData, sub.symSize, 0);
        bytes.count += sub.symSize;
    }
    for (i = 0; i < sub.relCount; ++i) {
        RELOC r = ((RELOC *)sub.relData)[i];
        r.off += pos;
        relocations.Append(&r, sizeof(r), 0);
        ++relocationCount;
    }
    return pos;
}

}

