// und_name_aux (p2symtab.obj): the name to show for a symbol.
struct tagMOD;
struct tagSYMBOL {
    char field_0[4];
    char *name;              // 4
    tagMOD *module;          // 8
    char field_c[0x14];
    unsigned flags;          // 0x20
    char field_24[0x10];
    unsigned char cls;       // 0x34
};
struct tagMOD {
    char field_0[0x388];
    unsigned flags388;       // 0x388
    char field_38c[0xc];
    unsigned flags398;       // 0x398
};
struct NameTls {
    char pad[0x850];
    tagMOD *module;          // 0x850
    char pad2[0x1008];
    char bufname[0x1020];     // 0x1858
    char bufname2[0x1020];    // 0x2878
};
extern __declspec(thread) NameTls tls_0;
extern int tls_index;
extern const unsigned short g_10018870[];
extern char g_1002a744[];

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
int __cdecl strcpy_s(char *dst, unsigned size, const char *src);
int __cdecl strcat_s(char *dst, unsigned size, const char *src);
char *__cdecl strchr(const char *s, int c);
extern "C" unsigned __cdecl strlen(const char *);
char *__fastcall cxx_undname_aux(char *name, int a2);

// @ 0x101193c0 open 58% regalloc: the 2005 body was adapted (TLS module at 0x850, 2012 buffers at 0x1858/0x2878, 2012 assert codes) but ours is 601 bytes vs 207 hot - the hot path is not yet collapsed like the original's, and the cxx_undname_aux/managed-name split differs 58%
char *__fastcall und_name_aux(tagSYMBOL *s, int a2, int a3)
{
    tagMOD *saved = tls_0.module;
    if (tls_0.module == 0)
        tls_0.module = s->module;
    char *name = s->name;
    if (name == 0)
        assert(g_10018870, 0xa23);
    char *r;
    if (name[0] == '?') {
        r = cxx_undname_aux(name, a2);
        if (*r == 0)
            r = name;
        if (*r != '?') {
            tls_0.module = saved;
            return r;
        }
        // a managed-code decorated name ("?Name@Class@@..."): rebuild it as Class::Name
        if (strlen(name) > 0x101f)
            assert(g_10018870, 0xa38);
        strcpy_s(tls_0.bufname, 0x1020, name + 1);
        r = strchr(tls_0.bufname, '@');
        if (r == 0)
            assert(g_10018870, 0xa13);
        *r = 0;
        tls_0.bufname2[0] = 0;
        char *cur = tls_0.bufname;
        for (int first = 0, room = 0x1020;;) {
            char *dot = strchr(cur, '.');
            char *next = cur;
            if (dot != 0) {
                *dot = 0;
                next = dot + 1;
            }
            char *seg = cur;
            if (first) {
                if (room <= (int)strlen(seg) + 2)
                    assert(g_10018870, 0xa26);
                strcat_s(tls_0.bufname2, room, g_1002a744);
                room -= 2;
            } else {
                if (room <= (int)strlen(seg))
                    assert(g_10018870, 0xa16);
                first = 1;
            }
            strcat_s(tls_0.bufname2, room, seg);
            room -= strlen(seg);
            if (dot == 0)
                break;
            if (*next == '.')
                next++;
            cur = next;
            if (room == 0)
                assert(g_10018870, 0xa01);
        }
        tls_0.module = saved;
        return tls_0.bufname2;
    }
    {
        unsigned fl = s->flags;
        if ((fl & 0x200000) != 0 && (s->cls == 1 || (s->cls == 4 && (fl & 0xc) == 0xc))) {
            tls_0.module = saved;
            return name;
        }
        if (s->cls == 4 && ((fl & 0x1c) == 0x10 || (fl & 0x1c) == 4)) {
            if ((tls_0.module->flags398 & 2) == 0) {
                if (strlen(name) > 0x101f)
                    assert(g_10018870, 0xacf);
                name++;
            } else {
                if (strlen(name) > 0x101f)
                    assert(g_10018870, 0xadb);
            }
            strcpy_s(tls_0.bufname, 0x1020, name);
            r = strchr(tls_0.bufname, '@');
            if (r == 0)
                assert(g_10018870, 0xaed);
            *r = 0;
            tls_0.module = saved;
            return tls_0.bufname;
        }
        if (!((char)tls_0.module->flags398 < 0 && (tls_0.module->flags398 & 0x40) != 0)) {
            if (s->cls == 4 && (fl & 0x1c) == 0xc) {
                tls_0.module = saved;
                return name;
            }
            tls_0.module = saved;
            return name + 1;
        }
    }
    tls_0.module = saved;
    return name;
}
