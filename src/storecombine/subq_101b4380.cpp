// build: /GS
// @ 0x101b4380 open 2% other: 1729 of the 1822 bytes are cold; only the hot prologue/call sequence (PpSsaFindDef, PpSsaIsBroadcast, early return) is reproduced, the whole broadcast-rewrite body is not
// PpSsaBroadcast: rewrites a store/load pair into a broadcast of a constant.
class Tuple;
struct Chaintbl {
    char field_0[0xa8];
    int field_a8;               // 0xa8
    int field_ac;               // 0xac
    int field_b0;               // 0xb0
};

Tuple *__fastcall PpSsaFindDef(Tuple *t, Tuple **out);
int __fastcall PpSsaIsBroadcast(Tuple *def, int n);

Tuple *__fastcall PpSsaBroadcast(Tuple *t, Chaintbl &chain)
{
    Tuple *result[1];
    Tuple *def = PpSsaFindDef(t, result);
    if (!PpSsaIsBroadcast(def, chain.field_ac))
        return 0;
    return result[0];
}
