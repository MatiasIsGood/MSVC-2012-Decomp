// @ 0x10116340 open 86% regalloc: 2005 logic adapted; the 2012 shares the SSMarkIsInstantiate/ModMarkExtEntryReferenced tail between the cls==4 and cls==1 paths, keeps ebx=1 and uses an 8-aligned frame, ours has a plain frame and a different first-difference order
// mod.obj: ModMarkSymAsReferenced. Mark a symbol as referenced and say whether it
// was newly marked. Adapted from the 2005 source; the 2012 branch structure and
// the constants are read off the listing (cls at 0x34, attr at 0x3b).

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char cls;              // 0x34
    char field_35;
    unsigned char field_36;         // 0x36
    char field_37[4];
    unsigned attr;                  // 0x3b
    char field_3f[0x15];
    void *field_54;                 // 0x54
    char field_58[4];
    unsigned field_5c;              // 0x5c
};
struct SSRREFS {
    SSRREFS *next;                  // 0x00
    void *refs;                     // 0x04
    tagSYMBOL *owner;               // 0x08
};

extern SSRREFS *InitRefList;

void to_be_emitted(tagSYMBOL *, int);
void SSMarkIsInstantiate(tagSYMBOL *);
void ModMarkExtEntryReferenced(tagSYMBOL *, int);
void ModMarkWeakEntryReferenced(tagSYMBOL *, int);
void ModMarkSymKeyListAsReferenced(void *);

int __fastcall ModMarkSymAsReferenced(tagSYMBOL *s, int x)
{
    if (s->cls == 4) {
        unsigned attr = s->attr;
        int ret = 0;
        if (attr & 0x10000) {
            if ((attr & 0x1e0) != 0x40)
                return 0;
            if (!(s->field_36 & 1)) {
                ModMarkWeakEntryReferenced(s, 1);
                return 1;
            }
            ret = 1;
        } else if ((attr & 0x1e0) == 0x80) {
            to_be_emitted(s, (s->field_36 >> 5) & 1);
            ret = 1;
        } else if ((attr & 0x8000) && !(s->field_5c & 0x20)) {
            to_be_emitted(s, (s->field_36 >> 5) & 1);
            if (attr & 0x400) {
                if (attr & 0x800)
                    SSMarkIsInstantiate(s);
                ModMarkExtEntryReferenced(s, 0);
                return ret;
            }
        } else {
            return 0;
        }
        SSMarkIsInstantiate(s);
        ModMarkExtEntryReferenced(s, 0);
        return ret;
    }
    if (s->cls == 1) {
        unsigned f = s->flags;
        if ((f & 0x20) == 0 || (f & 0x40) != 0) {
            if ((s->attr & 0x1e0) != 0x40) {
                tagSYMBOL *ext = (tagSYMBOL *)s->field_54;
                while (ext) {
                    if ((ext->attr & 0x8000) && !(ext->attr & 0x20000) && (s->attr & 0x80000)) {
                        s = ext;
                        break;
                    }
                    ext = *(tagSYMBOL **)ext;
                }
                to_be_emitted(s, (s->field_36 >> 5) & 1);
                SSMarkIsInstantiate(s);
                ModMarkExtEntryReferenced(s, 0);
                return 1;
            }
            to_be_emitted(s, (s->field_36 >> 5) & 1);
            return 1;
        }
        f |= 0x40;
        s->flags = f;
        if ((signed char)f < 0 && InitRefList != 0) {
            SSRREFS *r;
            for (r = InitRefList; r; r = r->next)
                if (r->owner == s) {
                    ModMarkSymKeyListAsReferenced(r->refs);
                    break;
                }
        }
    }
    return 1;
}
