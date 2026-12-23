// build: /GS ltcg
// Choosing where to split a switch's case list into jump-table runs.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    __int64 lo;             // +8
    __int64 hi;             // +10
    Tuple *t;               // +18
    int rest[11];           // +1c
};

extern __declspec(thread) int tls_dd08;              // Speed
extern const unsigned Switch_Parameters[][4];

// @ 0x101674f0 open 80% regalloc: 2005 source translated (/GS, gap temp); frame is 4 bytes short and the grouping loop keeps different registers/slots for run[] and c
long __fastcall SwJumpTableSplit(casenode_st *cases, long n, long unused, unsigned __int64 unused2)
{
    struct { __int64 lo, hi; int cnt; } run[0x6e];
    int nruns = 0;
    int minRun = Switch_Parameters[tls_dd08 == 0][0];
    casenode_st *c = cases;
    long left = n;
    int i, merged, j, best, bestAt, extra;
    long total;

    // Group the cases into dense runs: a run continues while the gap stays
    // under minRun per case.
    for (;;) {
        run[nruns].lo = c->lo;
        run[nruns].hi = c->hi;
        run[nruns].cnt = 1;
        for (;;) {
            if (--left == 0) {
                run[nruns].hi = c->hi;
                break;
            }
            c = c->next;
            __int64 gap = c->lo - run[nruns].hi;
            if (gap > 0
                && (gap > (__int64)minRun || gap < 0)
                && left != 1) {
                if ((__int64)2 * c->lo - run[nruns].lo <= c->next->lo)
                    break;
            }
            if ((__int64)run[nruns].cnt * minRun < c->lo - run[nruns].lo + 1)
                break;
            run[nruns].cnt++;
            run[nruns].hi = c->hi;
        }
        nruns++;
        if (nruns == 0x6d || left == 0)
            break;
    }
    if (nruns == 1)
        return n + 1;

    // Merge runs that are close together.
    for (i = 0; i < nruns; i++) {
        merged = 0;
        extra = 0;
        for (j = i + 1; j < nruns; j++) {
            if (run[j].lo - run[i].hi >= 0 && run[j].lo - run[i].hi >= 0xff)
                break;
            extra += run[j].cnt;
            merged++;
        }
        if (run[i].cnt + extra >= 10 && merged != 0) {
            run[i].hi = run[i + merged].hi;
            run[i].cnt += extra;
            for (j = i + merged + 1; j < nruns; j++)
                run[j - merged] = run[j];
            nruns -= merged;
        }
    }
    if (nruns < 2)
        return n + 1;

    best = 0xffffffff;
    bestAt = 0;
    for (i = 0; i < nruns; i++) {
        if (run[i].cnt > best) {
            best = run[i].cnt;
            bestAt = i;
        }
    }
    if (run[bestAt].cnt < Switch_Parameters[tls_dd08 == 0][0])
        return n + 1;
    if (run[0].cnt >= Switch_Parameters[tls_dd08 == 0][0])
        return run[0].cnt + 1;

    total = 0;
    i = 0;
    for (; i < nruns; i++) {
        if (n / 2 < total + run[i].cnt)
            break;
        total += run[i].cnt;
    }
    if (total != 0)
        return (long)total + 1;
    return run[i].cnt + 1;
}
