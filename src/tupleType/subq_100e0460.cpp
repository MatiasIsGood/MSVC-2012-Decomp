// @ 0x100e0460 open 10% partial: only the base-type dispatch skeleton is written; the jump-table arms (g_100e0644, not in the listing) and the per-size returns are not decoded yet
// TupleType::GetIndex: the index of the tuple type in the type tables
// (tupleType.obj). The body is a jump table over the base type
// ((bits >> 12) & 0x1f), each arm a switch over the byte size (bits & 0xfff)
// that returns a small index. The jump table contents are not in the listing,
// so the arms below are only the readable skeleton.
struct TupleType {
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int GetIndex() const;
};

int TupleType::GetIndex() const
{
    switch (BaseType()) {
    case 0:                         // one arm, as the listing shows it
        switch (bits & 0xfff) {
        case 1: return 6;
        case 2: return 6;
        case 3: return 6;
        case 4: return 6;
        case 6: return 6;
        }
        return 6;
    }
    return 0;
}
