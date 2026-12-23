int LiPrint(const char *fmt, ...);
extern __declspec(thread) int tls_98a0;
// @ 0x101d0570 forced copyprop L9#1 off; shrinkwrap off; order 2 4 < 3
void __fastcall LiSetColumn(int col)
{
    int cur = tls_98a0;
    if (col <= cur) {
        tls_98a0 += LiPrint(" ");
        return;
    }
    int count = col - cur;
    int tab = 8;
    int toTab = tab - cur % tab;
    if (toTab <= count && toTab != 0) {
        count -= toTab;
        LiPrint("\t");
        tls_98a0 += toTab;
    }
    while (count >= tab) {
        count -= tab;
        LiPrint("\t");
        tls_98a0 += tab;
    }
    while (count > 0) {
        --count;
        tls_98a0 += LiPrint(" ");
    }
}
