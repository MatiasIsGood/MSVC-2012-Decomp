// Adding an assembly name to the assembly list, with its widened name.
struct tagASSEMBLYLIST {
    char *name;                        // 0x0
    char field_4[4];
    unsigned short *wname;             // 0x8
    char field_c[0x38];
    int field_44;                      // 0x44
    tagASSEMBLYLIST *next;             // 0x48
};

extern tagASSEMBLYLIST *AssemblyList;

void *__fastcall getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned codePage, unsigned long flags, const char *str, int size,
    unsigned short *wide, int wideSize);

// @ 0x1013d7e0 open 75% inline: the original's inlined strcmp/strlen shapes and register homes differ; the list walk, the create path and the found path are reconstructed
int __fastcall CoffAddAssembly(char *name, tagASSEMBLYLIST **out)
{
    tagASSEMBLYLIST *prev = 0;
    tagASSEMBLYLIST *p;

    for (p = AssemblyList; p; prev = p, p = p->next) {
        const char *s1 = p->name;
        const char *s2 = name;
        int cmp;
        for (;;) {
            if (*s1 != *s2) {
                cmp = *s1 < *s2 ? -1 : 1;
                break;
            }
            if (!*s1) {
                cmp = 0;
                break;
            }
            s1++;
            s2++;
        }
        if (cmp == 0) {
            if (out)
                *out = p;
            return 0;
        }
    }

    char *s = name;
    while (*s)
        s++;
    int len = (int)(s - name);
    unsigned short *w = (unsigned short *)getmem(4, len * 2 + 2);
    MultiByteToWideChar(65001, 0, name, -1, w, len + 1);
    tagASSEMBLYLIST *a = (tagASSEMBLYLIST *)getmem(4, 0x4c);
    a->next = 0;
    a->field_44 = 0;
    a->name = name;
    a->wname = w;
    if (prev)
        prev->next = a;
    else
        AssemblyList = a;
    if (out)
        *out = a;
    return 1;
}
