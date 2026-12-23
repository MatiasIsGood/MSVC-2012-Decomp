// Computing whether two references have equal positions: intersects the loop
// bound coefficients of each dimension, walking the 2-bit direction fields.
#include "tuple.h"

class Tuple;
struct tagDDReference;

extern __declspec(thread) bool tls_f5d6; // overflow during dependence analysis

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
private:
    static void __fastcall DD_ComputePositionEqual(
        int dim, unsigned int directionBits, Coeff *posA, Coeff *posB,
        Coeff * const lo1, Coeff * const hi1, Coeff * const lo2, Coeff * const hi2,
        int common, Tuple ** const loops, tagDDReference *ref1, tagDDReference *ref2);
};

int __fastcall DD_ExtractLoopBoundCoeff(int level, int index, bool upper, int common,
                                       Tuple *loops[], tagDDReference *ref1, tagDDReference *ref2);

// @ 0x100ea6e0 open 45% frame: the expression chains and the per-dimension direction dispatch are approximated; the original reuses its SafeInt temporary slots (0x44-byte frame) where this source needs 0x70, and the peeled loop variants differ
void DataDependence::DD_ComputePositionEqual(
    int dim, unsigned int directionBits, Coeff *posA, Coeff *posB,
    Coeff * const lo1, Coeff * const hi1, Coeff * const lo2, Coeff * const hi2,
    int common, Tuple ** const loops, tagDDReference *ref1, tagDDReference *ref2)
{
    Coeff c1 = DD_ExtractLoopBoundCoeff(dim, 0, false, common, loops, 0, 0);
    Coeff c2 = DD_ExtractLoopBoundCoeff(dim, 0, true, common, loops, 0, 0);
    Coeff zero = 0;

    tls_f5d6 = false;

    if (-lo1[dim] <= hi1[dim]) {
        if (-lo1[dim] <= hi1[dim]) {
            *posA = -*posA + zero * c2 + lo1[dim] * c1;
            *posB = -*posB + zero * c2 + hi1[dim] * c1;
        } else {
            zero = 0;
        }
    } else {
        zero = 0;
    }

    for (int i = 1, shift = 2; i < dim; i++, shift += 2) {
        Coeff d1 = DD_ExtractLoopBoundCoeff(dim, 0, false, common, loops, 0, 0);
        Coeff d2 = DD_ExtractLoopBoundCoeff(dim, 1, false, common, loops, 0, 0);
        int dir = (directionBits >> shift) & 3;

        tls_f5d6 = false;
        switch (dir) {
        case 1:
            *posA = -*posA + zero * d2 + lo1[i] * dir;
            if (-lo2[i] <= hi2[i]) {
                *posB = -*posB + zero * d2 + hi1[i] * d1;
            } else {
                *posB = 0x7fffffff;
            }
            break;
        case 3:
            *posA = -*posA + zero * d2 + lo1[i] * dir;
            if (-lo2[i] <= hi2[i])
                *posB = -*posB + zero * d2 + hi1[i] * d1;
            else
                *posB = 0x7fffffff;
            break;
        default:
            *posA = -*posA + zero * d2 + lo1[i] * dir;
            *posB = -*posB + zero * d2 + hi1[i] * d1;
            break;
        }
        if (tls_f5d6) {
            *posA = 0x7fffffff;
            *posB = 0x7fffffff;
        }
    }
}
