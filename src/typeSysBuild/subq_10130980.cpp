// typeSysBuild.obj: TypeSystem::WalkFieldList<TIMappingVisitor> - walks an LF field list and feeds a mapping visitor.

struct lfFieldList {
    unsigned short count;   // 0
    unsigned short entries[1];
};
class TRP;
struct TIMappingVisitor;

void __fastcall ReadUnsigned(void *state);
void __fastcall SkipString(void *state);
void __fastcall SkipVirtualBaseClassLeaf(void *state);
void __fastcall WalkDependenciesOfTypeRecord(void *record, void *trp, TIMappingVisitor *visitor);

namespace TypeSystem {
class TRP {
public:
    char field_0[4];
    unsigned char *cursor;  // 4
    unsigned char *end;     // 8
    char field_c[0x24];
};
class TIMappingVisitor {
public:
    virtual void __fastcall Field(unsigned code, unsigned size, unsigned *value);
};

template<class Visitor>
void __fastcall WalkFieldList(const lfFieldList *list, int off, TRP *trp, Visitor &visitor);
}

// @ 0x10130980 open 35% partial: only the field-list loop skeleton and a few LF cases (0x1404 visitor vtable call + recursive walk, 0x1400/0x1402/0x1409 ReadUnsigned/SkipString, default SkipVirtualBaseClassLeaf) are reconstructed; the 0x1203 buffer setup, the memcpy/WalkDependenciesOfTypeRecord path and most case targets are not
template<class Visitor>
void __fastcall TypeSystem::WalkFieldList(const lfFieldList *list, int off, TRP *trp, Visitor &visitor)
{
    unsigned char *base = (unsigned char *)list;
    unsigned char *end = base + off;
    unsigned char *cursor = trp->cursor;
    unsigned stack[4];
    if (trp->end != cursor) {
        *(unsigned short *)cursor = 0x1203;
        trp->end = cursor + 2;
    }
    unsigned char *p = base + 2;
    stack[2] = (unsigned)p;
    void **vtbl;
    while (p < end) {
        unsigned short code = *(unsigned short *)p;
        unsigned char *start = p;
        switch (code) {
        case 0x1404:
            vtbl = *(void ***)&visitor;
            ((void (__fastcall *)(TIMappingVisitor *, unsigned, unsigned *))vtbl[0])(
                &visitor, *(unsigned *)(p + 4), &stack[3]);
            TypeSystem::WalkFieldList((const lfFieldList *)stack[3], 0, trp, visitor);
            p += 8;
            break;
        case 0x1510:
            break;
        case 0x150e:
            break;
        case 0x150f:
            break;
        case 0x1400:
            p += 8;
            ReadUnsigned(&stack[0]);
            break;
        case 0x1402:
            p += 8;
            SkipString(&stack[0]);
            break;
        case 0x1409:
            p += 8;
            ReadUnsigned(&stack[0]);
            break;
        default:
            p += 8;
            SkipVirtualBaseClassLeaf(&stack[0]);
            break;
        }
        stack[2] = (unsigned)p;
    }
}
template void __fastcall TypeSystem::WalkFieldList<TypeSystem::TIMappingVisitor>(
    const lfFieldList *, int, TRP *, TypeSystem::TIMappingVisitor &);





