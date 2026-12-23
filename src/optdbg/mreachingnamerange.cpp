// Orders reaching-name ranges by liveness, priority, start, end, storage and symbol.
namespace OptDbg {
struct ReachingNameRange {
    int field_0;
    struct RangeSym { char field_0[0x34]; unsigned char storage; } *symbol;
    unsigned field_8;
    unsigned field_c;
    unsigned start;
    unsigned flags;
    unsigned end;
    int ProgramKindPriority() const;
    bool operator<(const ReachingNameRange &o) const;
};

static __forceinline bool Less(bool a, bool b) { return a < b; }
static __forceinline int IsSet(unsigned flags) { if (flags & 1) return 1; return 0; }
static __forceinline unsigned char IsLive(unsigned flags) { return IsSet(flags); }
// @ 0x101dadd0 exact
bool ReachingNameRange::operator<(const ReachingNameRange &o) const
{
    if (IsLive(flags) != IsLive(o.flags))
        return IsLive(flags) < IsLive(o.flags);
    if (ProgramKindPriority() != o.ProgramKindPriority())
        return ProgramKindPriority() < o.ProgramKindPriority();
    if (start != o.start)
        return start < o.start;
    if (end != o.end)
        return end < o.end;
    if (symbol != o.symbol)
        return symbol->storage < o.symbol->storage;
    if (field_8 != o.field_8)
        return field_8 < o.field_8;
    return field_c < o.field_c;
}
}
