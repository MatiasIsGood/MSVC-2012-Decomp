// build: /GS
// @ 0x1018cf00 open 89%
// ModFileHash::AddSourceFile(const char *name, unsigned char hashLen, unsigned char hashType,
//     unsigned char *hash): the offset of the file's record {nameOff, len, type, hash, pad to 4}
// in the hash data; the same name+hash returns the same record. Entries with the same name are
// told apart by a probe counter in the map key.
#include "buffer.h"
#include <string.h>

namespace CPPCollectionClasses {

template <class K, class V, int N, class Alloc>
struct Map {
    struct Pair {
        K key;
        V value;
        bool operator==(const Pair &other) const;
    };
    struct PairHash {};
};

template <class T, int N, class Hash, class Alloc>
class HashedArray {
public:
    struct Row {
        unsigned state, field_4;
        T item;
    };
    HashedArray();
    bool Find(const T &, T *, unsigned *) const;
    void AppendHashed(const T &, unsigned *);
};

typedef Map<unsigned __int64, unsigned long, 256, PoolAlloc4> TheMap;
typedef TheMap::Pair ThePair;
typedef HashedArray<ThePair, 256, TheMap::PairHash, PoolAlloc4> TheArray;

}

extern "C" unsigned __fastcall DbgAddStringToStringTable(const char *text);
__declspec(noreturn) void __fastcall assert(const unsigned short *text, int line);
extern const unsigned short g_100278d8[];
extern const unsigned char g_100165a0[];

// The original keeps the one-byte append out of line, count update included.
template <> __declspec(noinline)
void CPPCollectionClasses::Array<unsigned char, 4096, PoolAlloc4>::Append(const unsigned char &item)
{
    CPPCollectionClasses::GrowableBuffer<PoolAlloc4>::Append(&item, 1, 0);
    ++count;
}

namespace DebugInfoClasses {

class ModFileHash : public CPPCollectionClasses::Array<unsigned char, 4096, PoolAlloc4> {
public:
    CPPCollectionClasses::TheArray entries;    // 0x1014
    unsigned long AddSourceFile(const char *name, unsigned char hashLen,
        unsigned char hashType, unsigned char *hash);
};

}

unsigned long DebugInfoClasses::ModFileHash::AddSourceFile(const char *name, unsigned char hashLen,
    unsigned char hashType, unsigned char *hash)
{
    CPPCollectionClasses::ThePair p;
    unsigned nameOff = DbgAddStringToStringTable(name);
    for (unsigned probe = 0; ; ++probe) {
        p.key = ((unsigned __int64)nameOff << 32) | probe;
        p.value = 0;
        if (!entries.Find(p, &p, 0)) {
            unsigned rec = count;
            if (rec & 3)
                assert(g_100278d8, 0x1cb);
            Append((const unsigned char *)&nameOff, 4);
            Append(hashLen);
            Append(hashType);
            Append(hash, hashLen);
            unsigned pad = (-(int)(hashLen - 2)) & 3;
            Append(g_100165a0, pad);
            p.key = ((unsigned __int64)nameOff << 32) | probe;
            p.value = rec;
            entries.AppendHashed(p, 0);
            return rec;
        }
        unsigned rec = p.value;
        unsigned char *r = (unsigned char *)data + rec;
        if (r[4] == hashLen && r[5] == hashType && memcmp(r + 6, hash, hashLen) == 0)
            return rec;
    }
}
