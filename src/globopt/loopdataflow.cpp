// Run the data-flow passes over a loop: availability, live out, altered symbols and exit availability.
struct tagLOOP;
struct tagBV;

void __fastcall GdfCalcLoopAvail(tagLOOP *loop, int flag);
void __fastcall GoptCalcLoopLiveOut(tagLOOP *loop, tagBV *out);
void __fastcall GoptCalcLoopAltered(tagLOOP *loop);
void __fastcall GoptCalcLoopExitAvailOut(tagLOOP *loop);
void __fastcall SbvFreeList(tagBV *bv);

struct Inner {
    char pad_0[4];
    void *field_4;                          // 4
};
struct Inner2 {
    char pad_0[0x30];
    void *field_30;                         // 0x30
    char pad_34[8];
    void *field_3c;                         // 0x3c
};
struct tagLOOP {
    char pad_0[0x14];
    Inner *field_14;                        // 0x14
};

// One view of the thread block keeps the compiler's TLS base computation shared by all four fields.
struct LoopTls {
    char pad_0[0xde18];
    void *de18;                             // 0xde18, available symbols
    tagBV *de1c;                            // 0xde1c, symbols altered in the loop
    tagBV *de20;                            // 0xde20, live-out symbols
    char pad_de24[0x14];
    void *de38;                             // 0xde38
};
extern __declspec(thread) LoopTls tls_0;

// @ 0x1015cdd0 forced frame align pad
void __fastcall GoptCalcLoopDataFlow(tagLOOP *loop, int flag)
{
    GdfCalcLoopAvail(loop, flag);
    tls_0.de18 = ((Inner2 *)loop->field_14->field_4)->field_30;
    tls_0.de38 = ((Inner2 *)loop->field_14->field_4)->field_3c;
    GoptCalcLoopLiveOut(loop, tls_0.de20);
    GoptCalcLoopAltered(loop);
    GoptCalcLoopExitAvailOut(loop);
    SbvFreeList(tls_0.de1c);
}
