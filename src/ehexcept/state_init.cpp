struct _eh_info {
    _eh_info *hashNext;
    int field_4;
    _eh_info *stackNext;
    int field_c;
    unsigned flags;
    int state, previous;
};
extern __declspec(thread) int tls_db14, tls_db1c, tls_db20, tls_db2c, tls_db30;
extern __declspec(thread) int tls_db34, tls_db38, tls_db3c, tls_db44, tls_db48, tls_db4c;
extern __declspec(thread) _eh_info *tls_db40;
extern __declspec(thread) _eh_info *tls_db50[32];

// @ 0x100c5630 exact
void init_ehinfo()
{
    tls_db14 = 0;
    tls_db1c = 0;
    tls_db34 = 0;
    tls_db4c = 0;
    tls_db2c = 0;
    tls_db30 = 0;
    tls_db20 = 0;
    tls_db38 = 0;
    tls_db3c = 0;
    tls_db40 = 0;
    tls_db44 = 0;
    tls_db48 = 0;
    for (int i = 0; i < 32; ++i)
        tls_db50[i] = 0;
}
