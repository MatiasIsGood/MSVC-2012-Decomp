// @ 0x1023d850 forced frame align pad
// build: ltcg
#include <map>
#include "pool.h"

struct DATASYMHLSL;
class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *);
};
typedef std::pair<const unsigned char *, const DATASYMHLSL *> GlobalSymPair;
typedef std::_Tree<std::_Tmap_traits<const unsigned char *, const DATASYMHLSL *, CompareUTFStrings, UTCPoolAllocator<8, GlobalSymPair>, false> > GlobalSymTree;

template std::pair<GlobalSymTree::iterator, bool> GlobalSymTree::insert<GlobalSymPair>(GlobalSymPair &&);
