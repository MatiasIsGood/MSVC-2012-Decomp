// Profile-guided code ordering (pogocg.obj).
#include "pogocg.h"


// @ 0x10207f70 exact
void __fastcall PogoCgAddToOrderList(tagSYMBOL *sym, unsigned index)
{
    g_103fa204[index] = sym->field_58;
}

// @ 0x102096c0 exact
tagSYMBOL *__fastcall PogoCgMapPogoSymIdToSsr(unsigned long id)
{
    unsigned slot = (id - PogoDbGetSymbolHashPrime()) >> 2;
    return (tagSYMBOL *)g_103fa21c[slot];
}

// @ 0x10208630 open frame: original keeps total/count as 64-bit in stack slots [ebp-8]/[ebp-4] and uses imul 0x64; ours keeps them in registers and calls alldiv; 147 vs 167 bytes
void __fastcall PogoCgEstimateRunTimeConstraints()
{
    if (Ltcg == 0)
        return;
    unsigned long long total = 0;
    unsigned max = 0;
    unsigned count = 0;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (node->sym->flags_ae & 0x800)
            continue;
        unsigned est = node->field_c3;
        if (est > max)
            max = est;
        total += est;
        count++;
    }
    if (total == 0)
        return;
    unsigned avg = alldiv((unsigned)(total * 100), 0, 0, (unsigned)count);
    if (count > (unsigned)-1) // 64-bit count high word
        return;
    if (count >= 1000)
        return;
    int lim = (OptRef != 0 ? 0 : 6) + 0x59;
    if ((unsigned)avg >= (unsigned)lim && (avg > (unsigned)lim || (unsigned)total >= (unsigned)lim))
        return;
    PogoSetPogoInstMemoryReservationMode(1);
}
// note frame: original keeps total/count as 64-bit in stack slots [ebp-8]/[ebp-4] and imul 0x64 on a known-zero high word; ours keeps them in registers and calls allmul; 167 vs 128 bytes

// @ 0x10209c40 forced frame align pad
void __fastcall PogoCgWpaPostPass()
{
    if (PogoMasterFlag.value == 2)
        PogoCgInitOrderList();
    if (PogoMasterFlag.value == 1)
        PogoCgEstimateRunTimeConstraints();
}

// @ 0x10209c10 exact
void __fastcall PogoCgTrackImportEntry(tagSYMBOL *sym)
{
    tagSYMBOL *head = g_103fa218;
    tagSYMBOL **link = &sym->field_80;
    sym->field_84 = &g_103fa218;
    *link = head;
    if (head)
        head->field_84 = link;
    g_103fa218 = sym;
}

// @ 0x10208300 exact
void __fastcall PogoCgDontProbe(tagSYMBOL *sym)
{
    if (tls_1073c == 2)
        tls_1073c = 0;
    sym->flags_ae |= 0x900;
}

// @ 0x10208f20 forced 0,4,1,2,5,6,3; counts entry=1000 bi@9.0=0:0:0 fill; speed off
unsigned __fastcall PogoCgGenerateLTCGOrderList()
{
    if (PogoPagePacker.value)
        return LayoutThreadLayoutNodes((tagCALLGRAPHNODE **)&EntryOrderList);
    tagSYMBOL **link = (tagSYMBOL **)&EntryOrderList;
    unsigned i = 0;
    for (++i; ; ++i) {
        if (i >= g_103fa208)
            break;
        tagSYMBOL *sym = (tagSYMBOL *)g_103fa204[i];
        if (!sym)
            break;
        *link = sym;
        link = &sym->field_18;
    }
    *link = 0;
    return i - 1;
}
