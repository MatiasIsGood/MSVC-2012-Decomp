// Advances the listing output by `count` columns using tabs and spaces.
int LiPrint(const char *fmt, ...);
extern __declspec(thread) int tls_98a0;

// @ 0x101cea50 forced 0,1,2,4,3,5,6,7,8,9,10,11,12; copyprop L10#3 off; shrinkwrap off
void __fastcall LiIndent(int count)
{
    if (count <= 0) {
        tls_98a0 += LiPrint(" ");
        return;
    }
    int cur = tls_98a0;
    int tab = 8;
    int toTab = tab;
    if (cur > tab)
        toTab -= cur % tab;
    else
        toTab -= cur;
    if (toTab <= count) {
        count -= toTab;
        LiPrint("\t");
        tls_98a0 += toTab;
        while (count >= 8) {
            LiPrint("\t");
            tls_98a0 += 8;
            count -= 8;
        }
    }
    while (count > 0) {
        --count;
        LiPrint(" ");
    }
}
