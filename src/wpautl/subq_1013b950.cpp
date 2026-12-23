// wpautl: whole-program analysis utilities.
// @ 0x1013b950 open 88% regalloc: prologue saves esi/edi late (shrink-wrapped), keep/nkept stack slots are swapped and the scan/relink loops allocate registers differently; register forcing is not available for this build 88%

struct tagWPARANGEDESC;
struct tagCONSTPARAMINFO;

struct tagCONSTPARAMINFO {
    unsigned char param;            // 0x0
    unsigned char field_1[0x17];
};

struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;          // 0x0
    char pad_4[0x25];
    unsigned char flags;           // 0x29
    char pad_2a[6];
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;           // 0x0
    char pad_1[3];
    tagWPARANGEDESC *range;         // 0x4
};

struct tagCALLGRAPHNODE {
    unsigned char field_0[0x28];
    tagCONSTPARAMINFO *constParams; // 0x28
    char field_2c[8];
    tagWPARANGEPARAMINFO *ranges;   // 0x34
};

char *getmem(unsigned pool, unsigned size);
int WpaParamIsConstProped(unsigned number, tagCONSTPARAMINFO *info);

// Keep only the ranges that can still decide a compare; rebuild the array in module memory.
void __fastcall WpaCompressRangeParamInfo(tagCALLGRAPHNODE *cg)
{
    tagWPARANGEPARAMINFO *info = cg->ranges;
    if (info == 0)
        return;
    unsigned char i = 0, keep, nkept = 0;
    while (info[i].param != 0) {
        tagWPARANGEDESC *lst =
            WpaParamIsConstProped(info[i].param, cg->constParams) ? 0 : info[i].range;
        while (lst != 0 && !keep) {
            if (((lst->flags >> 1) ^ lst->flags) & 1) {
                keep = 1;
                nkept++;
            } else {
                lst = lst->next;
            }
        }
        info[i].range = lst;
        if (keep) {
            tagWPARANGEDESC *prev = lst;
            for (tagWPARANGEDESC *p = lst->next; p != 0; p = p->next) {
                if ((((p->flags >> 1) ^ p->flags) & 1) != 0) {
                    prev->next = p;
                    prev = p;
                }
            }
            prev->next = 0;
        }
        i++;
    }
    if (nkept != 0) {
        tagWPARANGEPARAMINFO *out = (tagWPARANGEPARAMINFO *)getmem(5, nkept * 8 + 8);
        unsigned char j = 0;
        i = 0;
        while (info[i].param != 0) {
            tagWPARANGEDESC *p = info[i].range;
            if (p != 0) {
                out[j] = info[i];
                tagWPARANGEDESC *nd = (tagWPARANGEDESC *)getmem(5, 0x30);
                *nd = *p;
                out[j].range = nd;
                for (p = p->next; p != 0; p = p->next) {
                    tagWPARANGEDESC *n2 = (tagWPARANGEDESC *)getmem(5, 0x30);
                    *n2 = *p;
                    nd->next = n2;
                    nd = n2;
                }
                j++;
                nd->next = 0;
                if (j == nkept)
                    break;
            }
            i++;
        }
        out[nkept].param = 0;
        cg->ranges = out;
        return;
    }
    cg->ranges = 0;
}
