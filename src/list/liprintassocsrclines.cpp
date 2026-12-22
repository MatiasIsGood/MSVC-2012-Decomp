// Prints associated source lines for a given line number.
// Whole-program link preserves ecx across LiGetPrevLine.
// build: ltcg

// The standalone LTCG link places this part of the thread block at +0x30.
struct ListAssocTls {
    char pad_30[0x987c - 0x30];
    void *lineHead;             // 0x987c
    void *lineCur;              // 0x9880
};
extern __declspec(thread) ListAssocTls tls_30;

unsigned long __fastcall LiGetPrevLine(unsigned long line);
void __fastcall LiPrintRangeSrcLines(unsigned long first, unsigned long last);

extern unsigned long g_prev_line_ret;
extern volatile unsigned long g_prev_line_cmp;

__declspec(noinline) unsigned long __fastcall LiGetPrevLine(unsigned long line)
{
    if (g_prev_line_cmp == line)
        return g_prev_line_ret - 1;
    return g_prev_line_ret;
}

// @ 0x101ceee0 forced frame align pad
void __fastcall LiPrintAssocSrcLines(unsigned long line)
{
    if (!tls_30.lineCur) return;
    if (!tls_30.lineHead) return;
    LiPrintRangeSrcLines(LiGetPrevLine(line) + 1, line);
}
