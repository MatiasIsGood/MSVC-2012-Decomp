// Lifetime of the Lopt calculation scratch tuples.

class Tuple {
public:
    void *vtable;      // 0x0
    Tuple *next;       // 0x4
    char pad_8[0x10];  // 0x8
    Tuple *field_18;   // 0x18
    static Tuple *__fastcall MakeBlock();
    static void __fastcall Free(Tuple *t);
};
void __fastcall LoptCalcClear();

extern __declspec(thread) Tuple *tls_dde4;
extern __declspec(thread) Tuple *tls_dde8;
extern __declspec(thread) Tuple *tls_ddec;
extern __declspec(thread) Tuple *tls_ddf0;

// @ 0x1015be90 exact
void __fastcall LoptCalcTerm()
{
    LoptCalcClear();
    Tuple::Free(tls_dde4);
    Tuple::Free(tls_dde8);
    tls_dde4 = 0;
    tls_dde8 = 0;
}

// @ 0x1015be10 open schedule: the compiler hoists the load of tls_ddec above the store to tls_ddf0; volatile adds reloads
void __fastcall LoptScratchInit()
{
    tls_ddec = Tuple::MakeBlock();
    *(Tuple * volatile *)&tls_ddf0 = Tuple::MakeBlock();
    tls_ddf0->field_18 = tls_ddec;
    tls_ddec->next = tls_ddf0;
}

// @ 0x1015be50 forced reg t140 ecx; order 0 8 < 9
void __fastcall LoptCalcInit()
{
    tls_dde4 = Tuple::MakeBlock();
    tls_dde8 = Tuple::MakeBlock();
    tls_dde8->field_18 = tls_dde4;
    tls_dde4->next = tls_dde8;
}
