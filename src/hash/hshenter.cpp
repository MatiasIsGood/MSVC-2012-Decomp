// The value hash table of hash.obj: entering keys as locals or assertions.
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

tagSYM *__fastcall HshEnterAssertion(unsigned long key, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterLocal(unsigned long key, TupleType type);
void __cdecl HshMakeSrcList(unsigned count, ...);

// @ 0x100cf2e0 forced frame align pad; counts entry=1000 L2#1=990/10 L2#2=1/9; speed off
tagSYM *__fastcall HshEnter(unsigned long key, TupleType type, Tuple *a, Tuple *b)
{
    if (key >= 0x53f && key <= 0x544)
        return HshEnterAssertion(key, type, a, b);
    HshMakeSrcList(2, a, b);
    return HshEnterLocal(key, type);
}
