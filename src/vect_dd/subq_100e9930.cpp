// @ 0x100e9930 open 17% other: only the four DD_ExtractLoopBoundCoeff_ForRef calls, the overflow-flag setup and one SafeInt expression are reproduced; the other expression blocks, the 64-bit SafeInt chains and the cold range-clamp paths are not
// DataDependence::DD_ComputePositionAny: combines the loop-bound coefficients of one reference into a position.
class Tuple;
struct tagDDReference;

extern __declspec(thread) bool tls_f5d6;     // overflow during dependence analysis

class DDSafeIntException {
public:
    static void Overflow();
};

namespace msl { namespace utilities {
enum SafeIntError { Success, Overflow };

template<class T, class Policy> class SafeInt {
    T value;
public:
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
}}

typedef msl::utilities::SafeInt<int, DDSafeIntException> Coeff;

class DataDependence {
    static void __fastcall DD_ComputePositionAny(
        int,
        Coeff *,
        Coeff *,
        Coeff * const,
        Coeff * const,
        Coeff * const,
        Coeff * const,
        int,
        Tuple ** const,
        tagDDReference *,
        tagDDReference *);
};

int __fastcall DD_ExtractLoopBoundCoeff_ForRef(int, int, int, Coeff *, tagDDReference *);

void DataDependence::DD_ComputePositionAny(
    int a,
    Coeff *b,
    Coeff *c,
    Coeff * const d,
    Coeff * const e,
    Coeff * const f,
    Coeff * const g,
    int h,
    Tuple ** const i,
    tagDDReference *j,
    tagDDReference *k)
{
    Coeff c1 = DD_ExtractLoopBoundCoeff_ForRef(a, 0, h, c, j);
    Coeff c2 = DD_ExtractLoopBoundCoeff_ForRef(a, 1, h, c, j);
    Coeff c3 = DD_ExtractLoopBoundCoeff_ForRef(a, 0, h, c, k);
    Coeff c4 = DD_ExtractLoopBoundCoeff_ForRef(a, 1, h, c, k);

    tls_f5d6 = false;
    Coeff zero = 0;
    *b = *b - d[a] * c1 + e[a] * c3 - zero * c2 + zero * c4;
}
