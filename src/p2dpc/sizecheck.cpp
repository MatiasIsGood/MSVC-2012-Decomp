// Size check helpers from p2dpc.obj.  All five instantiations share one body.
#include "fleet/p2dpc_s018.h"
#include "fleet/tuple_s016.h"

#include "pool.h"
#include <map>

extern char g_1003eac0[];
extern char g_1003eac4[];

// The compiler's integer template-argument encoding is unusual: N=0 becomes
// $0A and N=1..4 become $00..$03.
template <int N>
void DPCCodeEmitter::GenSizeCheck(Tuple *t, unsigned key, BASE_TYPE_ID_TYPE bt, unsigned)
{
    typedef std::map<unsigned, long, std::less<unsigned>,
                     UTCPoolAllocator<8, std::pair<unsigned, long> > > Map;
    Map::iterator it;
    Tuple *tv;
    unsigned tupsize;
    unsigned symsize;
    tv = (N == 1 ? t->dst : t->src)->src;
    tupsize = GetTupHLSLSize(t);
    it = ((Map *)symmap)->find(key);
    // The map's payload sits 0x34 into its tree node; read the symbol key from there.
    struct SymbolNode { char pad[0x34]; tagSYM *sym; };
    SymbolNode *node = (SymbolNode *)it._Ptr;
    symsize = GetSymHLSLSize(node->sym);
    if (field_e8) {
        symsize >>= 2;
        tupsize >>= 2;
    }
    text.Append(g_1003eac0);
    GenVarUse(tv, 1, 0, 0);
    text.Format(g_1003eac4, symsize - tupsize);
    tupleVecOwner->vec->push_back(first);
    text.NewLine();
}

// @ 0x10227fd0 forced frame align pad
template void DPCCodeEmitter::GenSizeCheck<1>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10228070 open regalloc: same shared body, register/frame difference
template void DPCCodeEmitter::GenSizeCheck<2>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10228110 open regalloc: same shared body, register/frame difference
template void DPCCodeEmitter::GenSizeCheck<3>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x102281b0 open regalloc: same shared body, register/frame difference
template void DPCCodeEmitter::GenSizeCheck<4>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10228260 forced frame align pad
template void DPCCodeEmitter::GenSizeCheck<0>(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
