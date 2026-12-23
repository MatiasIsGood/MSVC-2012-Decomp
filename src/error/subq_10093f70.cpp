// Library map member from error.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;
typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> > WarningTree;
typedef std::_Tree_node<std::pair<tagMOD *const, WARNING_TABLE>, void *> WarningNode;

// @ 0x10093f70 open 92%
template WarningTree::iterator WarningTree::_Insert_at<WarningTree::value_type &, WarningNode *>(
    bool, WarningNode *, WarningTree::value_type &, WarningNode *);
