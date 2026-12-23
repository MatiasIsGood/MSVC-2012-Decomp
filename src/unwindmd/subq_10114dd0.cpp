// Building the unwind codes of an epilogue from the wrap region's op list.
#include "unwind.h"

struct tagFUNC;

int UWShouldEmitEpilogUnwind();
tagWRAPRGN *__fastcall UWFindEmittedParent(tagWRAPRGN *r);
tagUWLIST *__fastcall UWBuildEpilogUnwindOpList(tagFUNC *f, tagWRAPRGN *w,
                                                unsigned int &a, int &b, int &c);
tagUWLIST *__fastcall UWMakeEpilogUnwindOp(tagUWLIST *prev, unsigned char b, unsigned char a);
tagUWLIST *__fastcall MscRevList(tagUWLIST *list);

int __fastcall UWBuildEpilogUnwindCodes(tagFUNC *f, tagWRAPRGN *rgn);

// @ 0x10114dd0 open 88% layout: the hot guard is followed by the profile-moved cold body in the original, and several references ([ebp-8]/[ebp-4]/[ebp-0xc]) are kept in different slots; the byte at rgn+0x2c is a flag byte
int __fastcall UWBuildEpilogUnwindCodes(tagFUNC *f, tagWRAPRGN *rgn)
{
    tagUWLIST *list;
    unsigned int var8;
    int var4;
    int varC;
    int total;

    if (!UWShouldEmitEpilogUnwind())
        return 0;

    if (rgn->parent != 0 && UWFindEmittedParent(rgn) == 0)
        return 0;
    if (rgn->codes == 0 || (rgn->flags & 8) != 0)
        return 0;

    var8 = 0;
    list = UWBuildEpilogUnwindOpList(f, rgn, var8, var4, varC);
    if (varC == 0)
        return 0;

    total = 0;
    for (tagUWLIST *op = list; op; op = op->next)
        total += op->slots;

    if (list && var4 == 0) {
        ((unsigned char *)rgn)[0x2c] = (((unsigned char *)rgn)[0x2c] & 0xfa) | 2;
        return 0;
    }

    total++;
    int rev = total & 1;
    if (rev)
        total++;
    if ((unsigned)rgn->slots + total > 0x100)
        return 0;

    ((unsigned char *)rgn)[0x2c] = (((unsigned char *)rgn)[0x2c] & 0xfa) | 2;
    tagUWLIST *rl = MscRevList(list);
    if (!rev) {
        tagUWLIST *op = UWMakeEpilogUnwindOp(rl, 0, 0);
        rl = op;
        if (op) {
            for (; op; op = op->next) {
                tagUWLIST *nx = op->next;
                op->next = rgn->codes;
                rgn->slots++;
                rgn->codes = op;
            }
        }
    }
    tagUWLIST *last = UWMakeEpilogUnwindOp(rgn->codes, (unsigned char)var8, var4 == 1);
    last->slots = 1;
    rgn->slots++;
    rgn->codes = last;
    return varC;
}
