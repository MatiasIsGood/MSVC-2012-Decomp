// build: ltcg /Ob1
// @ 0x100e9200 open 88% other: main-path SafeInt chain, the shared cold normalisation blocks and the per-level loop are reconstructed approximately; operand order and temp reuse inside the chains are inferred from the listing, not proven
// DataDependence::DD_ComputePositionLessThan
class Tuple;
struct tagDDReference;

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;

struct DDTlsBlock {
    char field_0[0xf5d6];
    bool overflow; // 0xf5d6, set by a checked operation that overflowed
};
static __forceinline DDTlsBlock *DDTls() { return (DDTlsBlock *)((void **)__readfsdword(0x2c))[tls_index]; }

class DDSafeIntException {
public:
    static void Overflow() { DDTls()->overflow = true; }
};

namespace msl { namespace utilities {
enum SafeIntError { Success, Overflow };

namespace details {
template<class T, class Policy, int Method> class NegationHelper {
public:
    static SafeIntError Negative(T, T &);
};
template<class T, class U, class Policy, int Method> class SafeCastHelper {
public:
    static SafeIntError Cast(U, T &);
};
template<class T, class U, class Policy, int Method> class MultiplicationHelper {
public:
    static SafeIntError Multiply(const T &, const U &, T &);
};
template<class T, class U, class Policy, int Method> class AdditionHelper {
public:
    static SafeIntError Addition(const T &, const U &, T &);
};
template<> SafeIntError NegationHelper<int, DDSafeIntException, 1>::Negative(int value, int &out)
{
    if (value == (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = -value;
    return Success;
}
template<> SafeIntError SafeCastHelper<int, __int64, DDSafeIntException, 4>::Cast(__int64 value, int &out)
{
    if (value > 0x7fffffff || value < (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)value;
    return Success;
}
template<> SafeIntError MultiplicationHelper<int, int, DDSafeIntException, 1>::Multiply(
    const int &a, const int &b, int &out)
{
    __int64 product = (__int64)a * b;
    if (product > 0x7fffffff || product < (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)product;
    return Success;
}
template<> SafeIntError AdditionHelper<int, int, DDSafeIntException, 6>::Addition(
    const int &a, const int &b, int &out)
{
    __int64 sum = (__int64)a + b;
    if (sum > 0x7fffffff || sum < (int)0x80000000) {
        DDSafeIntException::Overflow();
        return Overflow;
    }
    out = (int)sum;
    return Success;
}
}

template<class T, class Policy> class SafeInt {
    T value;
public:
    SafeInt() {}
    SafeInt(T n) : value(n) {}
    SafeInt(const SafeInt &other) : value(other.value) {}
    T Value() const { return value; }
    SafeInt operator-() const;
    SafeInt operator+(SafeInt) const;
    SafeInt operator-(SafeInt) const;
    SafeInt operator*(SafeInt) const;
    template<class U> SafeInt &operator=(const U &);
    template<class U> SafeInt operator+(U) const;
    template<class U> SafeInt operator-(U) const;
    template<class U> SafeInt operator*(U) const;
    template<class U> bool operator<=(U) const;
    template<class U> bool operator>=(U) const;
};

typedef SafeInt<int, DDSafeIntException> Coeff;
typedef details::SafeCastHelper<int, __int64, DDSafeIntException, 4> Narrow;
typedef details::AdditionHelper<int, int, DDSafeIntException, 6> Add;
typedef details::MultiplicationHelper<int, int, DDSafeIntException, 1> Mul;

template<> __declspec(noinline) Coeff Coeff::operator-() const
{
    int result;
    details::NegationHelper<int, DDSafeIntException, 1>::Negative(value, result);
    return result;
}
template<> __declspec(noinline) Coeff Coeff::operator+(Coeff rhs) const
{
    int result = 0;
    Add::Addition(value, rhs.Value(), result);
    return result;
}
template<> __declspec(noinline) Coeff Coeff::operator-(Coeff rhs) const
{
    int result = 0;
    Narrow::Cast((__int64)value - rhs.Value(), result);
    return result;
}
template<> __declspec(noinline) Coeff Coeff::operator*(Coeff rhs) const
{
    int result = 0;
    Mul::Multiply(value, rhs.Value(), result);
    return result;
}
template<class T, class P> template<class U> __declspec(noinline)
SafeInt<T, P> SafeInt<T, P>::operator-(U) const
{
    T result = 0;
    details::SafeCastHelper<T, __int64, P, 4>::Cast((__int64)value - 1, result);
    return result;
}
template Coeff Coeff::operator-<int>(int) const;

template<class T, class P> template<class U>
bool SafeInt<T, P>::operator>=(U) const
{
    return value >= 0;
}
template bool Coeff::operator>=<int>(int) const;
}}

class DataDependence {
    static int DD_ExtractLoopBound(Tuple *, bool, int, int);
    static int DD_ExtractLoopBoundCoeff(int, int, bool, int, Tuple *[], tagDDReference *, tagDDReference *);
    static void __fastcall DD_ComputePositionLessThan(
        int,
        msl::utilities::SafeInt<int, DDSafeIntException> *,
        msl::utilities::SafeInt<int, DDSafeIntException> *,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        msl::utilities::SafeInt<int, DDSafeIntException> * const,
        int,
        Tuple ** const,
        tagDDReference *,
        tagDDReference *);
};

__declspec(noinline) int DataDependence::DD_ExtractLoopBound(Tuple *loop, bool upper, int level, int index)
{
    return (loop ? level : 0) + (upper ? index : -index);
}

__declspec(noinline) int DataDependence::DD_ExtractLoopBoundCoeff(int level, int index, bool upper, int common,
                                                                  Tuple *loops[], tagDDReference *, tagDDReference *)
{
    if (level > common)
        return upper ? 0x7fffffff : (int)0x80000000;
    return DD_ExtractLoopBound(loops[level], upper, level, index);
}

typedef msl::utilities::SafeInt<int, DDSafeIntException> Coeff;

void DataDependence::DD_ComputePositionLessThan(
    int level,
    Coeff *pos1,
    Coeff *pos2,
    Coeff * const a1,
    Coeff * const a2,
    Coeff * const b1,
    Coeff * const b2,
    int common,
    Tuple ** const loops,
    tagDDReference *r1,
    tagDDReference *r2)
{
    Coeff upper = DD_ExtractLoopBoundCoeff(level, 0, true, common, loops, r1, r2);
    Coeff lower = DD_ExtractLoopBoundCoeff(level, 0, false, common, loops, r1, r2);

    DDTlsBlock *tls = DDTls();
    tls->overflow = false;

    bool nonneg = a1[level] >= 0;
    int s = nonneg ? a1[level].Value() : 0;
    Coeff x;
    if (a1[level] >= 0)
        x = Coeff(0);
    else
        x = -a1[level];
    Coeff y = x + a2[level];
    if (y >= 0) {
        Coeff x2 = a1[level] >= 0 ? Coeff(0) : -a1[level];
        Coeff z = x2 + a2[level];
        if (z >= 0) {
            Coeff x3 = a1[level] >= 0 ? Coeff(0) : -a1[level];
            Coeff u = x3 + a2[level];
            Coeff t = x + s;
            Coeff m = t * lower;
            Coeff n = upper - 0;
            Coeff p = u * n;
            *pos1 = *pos1 - p + m - a2[level];
        } else {
            Coeff xb = a1[level] >= 0 ? Coeff(0) : -a1[level];
            Coeff ub = xb + a2[level];
            Coeff pb = ub - a2[level];
            *pos1 = *pos1 + pb;
        }
    } else {
        Coeff xa = a1[level] >= 0 ? Coeff(0) : -a1[level];
        Coeff ua = xa + a2[level];
        Coeff pa = ua - a2[level];
        *pos1 = *pos1 + pa;
    }
    if (tls->overflow)
        *pos1 = (int)0x80000000;

    tls->overflow = false;
    Coeff s2 = b1[level] >= 0 ? Coeff(0) : -b1[level];
    Coeff x4 = b1[level] >= 0 ? b1[level] : Coeff(0);
    Coeff y2 = x4 - b2[level];
    if (y2 >= 0) {
        Coeff v4 = Coeff(0);
        if (b1[level] >= 0) {
            Coeff v8 = b1[level];
            Coeff d8 = v8 - b2[level];
            if (d8 >= 0) {
                if (b1[level] >= 0) {
                    v8 = b1[level];
                    Coeff d44 = v8 - b2[level];
                    Coeff a34 = v4 + s2;
                    Coeff m3c = a34 * lower;
                    Coeff n30 = upper - 0;
                    Coeff m28 = d44 * n30;
                    Coeff a40 = *pos2 + m3c;
                    Coeff s48 = a40 - m28;
                    Coeff s2c = s48 - b2[level];
                    *pos2 = s2c;
                } else {
                    Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
                    Coeff vn = xn + a2[level];
                    *pos2 = *pos2 + vn - a2[level];
                }
            } else {
                Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
                Coeff vn = xn + a2[level];
                *pos2 = *pos2 + vn - a2[level];
            }
        } else {
            Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
            Coeff vn = xn + a2[level];
            *pos2 = *pos2 + vn - a2[level];
        }
    } else {
        Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
        Coeff vn = xn + a2[level];
        *pos2 = *pos2 + vn - a2[level];
    }
    if (tls->overflow)
        *pos2 = 0x7fffffff;

    for (int l = 1; l < level; ++l) {
        Coeff lo = DD_ExtractLoopBoundCoeff(level, l, false, common, loops, r1, r2);
        Coeff hi = DD_ExtractLoopBoundCoeff(level, l, true, common, loops, r1, r2);
        tls->overflow = false;
        Coeff c4 = a1[level];
        a1[l] = a1[l] + c4 * lo;
        if (tls->overflow)
            a1[l] = 0x7fffffff;
        Coeff z64 = Coeff(0) + a2[level];
        if (z64 >= 0) {
            Coeff x68 = Coeff(0);
            if (a1[level] >= 0) {
                Coeff z58 = Coeff(0) + a2[level];
                if (z58 >= 0) {
                    if (a1[level] >= 0) {
                        Coeff z60 = Coeff(0) + a2[level];
                        Coeff mC0 = x68 * lo;
                        Coeff mA8 = z60 * hi;
                        a1[l] = a1[l] + mA8 - mC0;
                        if (tls->overflow)
                            a1[l] = 0x7fffffff;
                        Coeff z40 = Coeff(0);
                        if (b1[level] >= 0) {
                            b1[l] = b1[l] - z40 * lo;
                            if (tls->overflow)
                                b1[l] = 0x7fffffff;
                            Coeff v2c = b1[level];
                            Coeff s9c = v2c - b2[level];
                            if (s9c >= 0) {
                                Coeff z30 = Coeff(0);
                                if (b1[level] >= 0) {
                                    Coeff v44 = b1[level];
                                    Coeff sB4 = v44 - b2[level];
                                    if (sB4 >= 0) {
                                        if (b1[level] >= 0) {
                                            Coeff v54 = b1[level];
                                            Coeff sBC = v54 - b2[level];
                                            Coeff mC4 = z30 * lo;
                                            Coeff mCC = sBC * hi;
                                            b2[l] = b2[l] - mCC + mC4;
                                            if (tls->overflow)
                                                b2[l] = 0x7fffffff;
                                        } else {
                                            Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
                                            Coeff vn = xn + a2[level];
                                            b2[l] = b2[l] + vn - a2[level];
                                        }
                                    } else {
                                        Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
                                        Coeff vn = xn + a2[level];
                                        b2[l] = b2[l] + vn - a2[level];
                                    }
                                } else {
                                    Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
                                    Coeff vn = xn + a2[level];
                                    b2[l] = b2[l] + vn - a2[level];
                                }
                            }
                        } else {
                            Coeff xn = b1[level] >= 0 ? Coeff(0) : -b1[level];
                            Coeff vn = xn + a2[level];
                            b1[l] = b1[l] + vn - a2[level];
                        }
                    } else {
                        Coeff xn = a1[level] >= 0 ? Coeff(0) : -a1[level];
                        Coeff vn = xn + a2[level];
                        a1[l] = a1[l] + vn - a2[level];
                    }
                }
            } else {
                Coeff xn = a1[level] >= 0 ? Coeff(0) : -a1[level];
                Coeff vn = xn + a2[level];
                a1[l] = a1[l] + vn - a2[level];
            }
        }
    }
}
