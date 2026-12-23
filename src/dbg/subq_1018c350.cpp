// @ 0x1018c350 open 68%
// IdScopeManager::Emit (dbg.obj): writes the module's ID and scope debug
// subsections (0xf6, 0xf7, 0xf8). Reconstructed from the disassembly; the
// container types come from the public names the original calls.
// build: /EHs-c- /GS /Ob1
#include "pool.h"
#include <vector>
#include <map>

struct tagMOD;
struct tagSYMBOL { char field_0[8]; tagMOD *field_8; char field_c[0x20]; unsigned field_2c; };
struct tagMOD { char field_0[0x2c8]; class IdScopeManager *scope; };
namespace DebugInfoClasses { class V7DebugSSectionWriter; }

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
}

typedef UTCPoolAllocator<8, unsigned long> LongPool8;
typedef UTCPoolAllocator<4, unsigned long> LongPool4;
typedef std::vector<unsigned long, LongPool8> LongVec8;
typedef std::vector<unsigned long, LongPool4> LongVec4;
typedef std::vector<CodeViewInfo::tagLocalIdAndGlobalIdPair,
                  UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > PairVec;
typedef std::vector<LongVec4, UTCPoolAllocator<4, LongVec4> > LongVec4Vec;

struct ScopeIds {
    unsigned field_0, field_4, field_8;
};

// Offsets read off 0x1018c350 (id_scope.cpp has the field roles).
struct IdScopeManager {
    tagMOD *module;                 // 0x00
    char field_4[8];                // 0x04
    char field_c[4];                // 0x0c
    unsigned field_10;              // 0x10
    char field_14[8];               // 0x14
    void **field_1c;                // 0x1c  array of wide-named objects
    unsigned field_20;              // 0x20
    unsigned field_24;              // 0x24
    LongVec4Vec field_28;           // 0x28
    char field_34[8];               // 0x34  source line tree
    char field_3c[8];               // 0x3c  extra file tree
    bool field_44;                  // 0x44
    unsigned field_48;              // 0x48
    unsigned __fastcall EncodeIdCrossScope(tagMOD *, bool, unsigned);
    void Emit();
};

struct WideNamed {
    char field_0[8];
    const wchar_t *name;            // 0x08
};

namespace DebugInfoClasses {
struct DebugSSectionWriter {
    tagSYMBOL *section;            // 0x00
    char field_4[0x1430];          // 0x04: SymbolBuffer<4096>, Buffer<1024>, count, ...
    V7DebugSSectionWriter *next;   // 0x1430
    DebugSSectionWriter(tagSYMBOL *);
};
class V7DebugSSectionWriter : public DebugSSectionWriter {
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym) {}
    void WriteSubsection(int, const void *, unsigned);
};
}

extern "C" {
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const wchar_t *, int, char *, int, const char *, int *);
}
extern __declspec(thread) void *tls_dccc;
unsigned DbgAddStringToStringTable(const char *);
tagSYMBOL *symlook(unsigned long, tagMOD *);
unsigned __fastcall EncodeIdCrossScope(tagMOD *, bool, unsigned);
void *__cdecl _alloca(unsigned);

typedef std::map<tagSYMBOL *, std::pair<unsigned long, unsigned long>,
                 std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *const, std::pair<unsigned long, unsigned long> > > > LineMap;
typedef std::map<tagSYMBOL *, LongVec4, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *const, LongVec4> > > FileIdsMap;

struct LineMapHolder { LineMap value; };
struct FileIdsMapHolder { FileIdsMap value; };

// The two trees at 0x34 and 0x3c.
static __forceinline LineMap &SourceLines(IdScopeManager *self)
{
    return ((LineMapHolder *)((char *)self + 0x34))->value;
}
static __forceinline FileIdsMap &ExtraFiles(IdScopeManager *self)
{
    return ((FileIdsMapHolder *)((char *)self + 0x3c))->value;
}

void IdScopeManager::Emit()
{
    IdScopeManager *self = this;
    LongVec8 ids;
    LongVec4Vec names;
    unsigned i;

    if (SourceLines(self).begin() != SourceLines(self).end()) {
        ids.push_back(self->field_44 ? 1 : 0);
    }
    for (LineMap::iterator it = SourceLines(self).begin(); it != SourceLines(self).end(); ++it) {
        unsigned id = self->module->scope->EncodeIdCrossScope(
            (tagMOD *)it->first->field_8, true, it->first->field_2c);
        ids.push_back(id);
        ids.push_back(it->second.first);
        ids.push_back(it->second.second);
        if (self->field_44) {
            FileIdsMap::iterator found = ExtraFiles(self).find(it->first);
            if (found != ExtraFiles(self).end()) {
                ids.push_back((unsigned)found->second.size());
                ids.insert(ids.end(), found->second.begin(), found->second.end());
            } else {
                ids.push_back(0);
            }
        }
    }

    PairVec pairs(self->field_10); // one per used ID
    unsigned k = 0;
    for (FileIdsMap::iterator it = ExtraFiles(self).begin(); it != ExtraFiles(self).end(); ++it) {
        pairs[k].localId = (unsigned)(unsigned long)it->first;
        pairs[k].globalId = pairs[k].localId;
        ++k;
    }

    LongVec8 extra;
    for (i = 0; i < self->field_28.size(); ++i) {
        LongVec4 tmp(self->field_28[i]);
        WideNamed *obj = (WideNamed *)self->field_1c[i];
        int len = WideCharToMultiByte(0xfde9, 0, obj->name, -1, 0, 0, 0, 0);
        char *buf = (char *)_alloca(len);
        WideCharToMultiByte(0xfde9, 0, obj->name, -1, buf, len, 0, 0);
        unsigned id = DbgAddStringToStringTable(buf);
        extra.push_back(id);
        extra.push_back((unsigned)tmp.size());
        extra.insert(extra.end(), tmp.begin(), tmp.end());
    }

    {
        DebugInfoClasses::V7DebugSSectionWriter writer((tagSYMBOL *)symlook(7, self->module));
        writer.WriteSubsection(0xf8, &pairs[0],
                               ((char *)&pairs[0] + (pairs.size() * 8)) - (char *)&pairs[0]);
    }
    {
        DebugInfoClasses::V7DebugSSectionWriter writer((tagSYMBOL *)symlook(7, self->module));
        writer.WriteSubsection(0xf7, extra.empty() ? 0 : &extra[0],
                               extra.size() * sizeof(unsigned long));
    }
    {
        DebugInfoClasses::V7DebugSSectionWriter writer((tagSYMBOL *)symlook(7, self->module));
        writer.WriteSubsection(0xf6, ids.empty() ? 0 : &ids[0],
                               ids.size() * sizeof(unsigned long));
    }
}







