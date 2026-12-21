class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned short offset;
    short field_1a;
    int size;
    char field_20[0x23];
    int alignment;
};
#pragma pack(pop)
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Tls, STls;
int MdmDataAlignment(tagSYMBOL *);

// @ 0x10064da0 open 84% regalloc: the aligned offset spills instead of staying in EBX and STls leaves EAX.
tagSYMBOL *MdmGetShortSegment(tagSYMBOL *sym, tagSYMBOL *segment)
{
    if (!Ltcg.value)
        return 0;
    if (segment != Tls.value)
        return 0;
    if (Fcvtcil.value)
        return 0;
    int alignment = MdmDataAlignment(sym);
    tagSYMBOL *shortSegment = STls.value;
    unsigned short offset = (shortSegment->offset + alignment - 1) & ~(alignment - 1);
    int existing = shortSegment->alignment;
    int maxAlign = alignment > existing ? alignment : existing;
    int reserve = (unsigned short)(maxAlign + 3) & (unsigned short)~(maxAlign - 1);
    if (offset + sym->size <= 128 - reserve)
        return shortSegment;
    return 0;
}
