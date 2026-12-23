// Align a function start for hot-patching: round a value to a power-of-two
// boundary taken from the symbol, with a small adjustment near the boundary.
#pragma pack(push, 1)
struct HotPatchSym {
    char gap[0x43];
    int alignment;                                  // +0x43, unaligned dword
};
#pragma pack(pop)

struct tagSYMBOL;

// @ 0x100f6960 forced 0,1,3,4,5,10,2,6,8,9,7; reg _delta$1 esi; reg _room$1 edi
long __fastcall MdmAlignFuncStartForHotPatch(long delta, tagSYMBOL *sym, int useSym, int flag)
{
    long align = useSym ? ((HotPatchSym *)sym)->alignment : 1;
    long room = (align - delta) & (align - 1);
    __assume(room >= 0);
    if (!flag) {
        if (!delta)
            return 0;
        long needed = useSym ? 6 : 0;
        if (room < needed)
            return (needed - 1 + align + delta) & ~(align - 1);
    }
    return (delta - 1 + align) & ~(align - 1);
}
