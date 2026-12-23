// @ 0x101576c0 open 80% regalloc: the 64-bit algorithm (Hacker's Delight 10-1) and all three CRT helper calls match; the original keeps more values in the ebp frame (p at [ebp-0x28], t at [ebp-4]/[ebp-0x14]/[ebp-0x18]) and materialises t as (0x80000000, low>>31) while ours keeps p at [ebp-0x20] and computes t = 0x80000000 + (d>>63) in the low half; the initial d-3 table test and the loop's q1/delta compares branch differently.
// The multiplier and shift that divide a signed 64-bit number by a constant
// (Hacker's Delight, figure 10-1), mulshift.obj.
struct smag64 {
    unsigned __int64 multiplier;
    int shift;
};
extern smag64 g_10001750[];
extern __declspec(thread) smag64 tls_f610;

smag64 *MsGetSignedMagic64(__int64 d)
{
    if ((unsigned __int64)d < 13 && d >= 3)
        return &g_10001750[d - 3];
    unsigned __int64 ad = d;
    if (d < 0)
        ad = -ad;
    unsigned __int64 t = 0x80000000 + ((unsigned __int64)d >> 63);
    unsigned __int64 anc = t - 1 - t % ad;
    int p = 63;
    unsigned __int64 q1 = 0x80000000 / anc;
    unsigned __int64 r1 = 0x80000000 - q1 * anc;
    unsigned __int64 q2 = 0x80000000 / ad;
    unsigned __int64 r2 = 0x80000000 - q2 * ad;
    unsigned __int64 delta;
    do {
        p++;
        q1 *= 2;
        r1 *= 2;
        if (r1 >= anc) {
            q1++;
            r1 -= anc;
        }
        q2 *= 2;
        r2 *= 2;
        if (r2 >= ad) {
            q2++;
            r2 -= ad;
        }
        delta = ad - r2;
    } while (q1 < delta || (q1 == delta && r1 == 0));
    tls_f610.multiplier = q2 + 1;
    if (d < 0)
        tls_f610.multiplier = -tls_f610.multiplier;
    tls_f610.shift = p - 64;
    return &tls_f610;
}
