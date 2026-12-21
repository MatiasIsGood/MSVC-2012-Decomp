// build: ltcg
// LtcgPatchMbyte (ltcg.obj).
// Its only caller in c2.dll (LtcgDirective, 0x101006b0 cold block 0x102a778a) passes
// pos = 0 and count = 3; under /LTCG those constants propagate into the body while
// keeping the 4-byte frame slot. Taking g_103e7f88's address in the driver prevents
// single-file LTCG from hoisting the buffer pointer out of the byte loop.
extern int g_103e7f8c;
extern char *g_103e7f88;

void __fastcall ltcg_keep_mbyte_buf_aliased(char **p);

// @ 0x101d1950 forced reg t144 cl
__declspec(noinline) void __fastcall LtcgPatchMbyte(const char *str, int pos, int count)
{
    if (g_103e7f8c) {
        if (count) {
            do {
                g_103e7f88[pos] = *str;
                ++pos;
                ++str;
            } while (--count);
        }
    }
}

void ltcg_patch_mbyte_driver(const char *s)
{
    ltcg_keep_mbyte_buf_aliased(&g_103e7f88);
    LtcgPatchMbyte(s, 0, 3);
}
