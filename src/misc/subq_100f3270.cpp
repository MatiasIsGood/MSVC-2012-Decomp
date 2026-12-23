// build: /EHs-c-
// @ 0x100f3270 open 60%
// misc.obj: codegen timing summary, printed with dbprint. The whole body is cold
// (the original was profiled) and only runs when g_103e815c is set.
// The original c2.dll was built with exceptions off in the STL.
#define _HAS_EXCEPTIONS 0
#include <map>
#include <vector>
#include <algorithm>
#include <utility>
#include "pool.h"

struct tagSYMBOL {
    int field_4;
    unsigned field_20;      // flags
    void *field_58;
};

union _LARGE_INTEGER {
    struct { unsigned LowPart; int HighPart; };
    __int64 QuadPart;
};

typedef std::pair<_LARGE_INTEGER, _LARGE_INTEGER> TimingRange;
typedef std::map<tagSYMBOL *, TimingRange, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, TimingRange> > > CodeGenTimingMap;

extern int g_103e815c;                 // 0x103e815c: timing summary enabled
extern int g_MTDependencyGraph;        // 0x103e8184 (dereferenced as a class)
extern void __cdecl dbprint(const char *, ...);
extern double real;                   // 0x10028a78: 100.0
extern double real_41f0000000000000;   // 2^32, the unsigned int conversion constant

extern const char *g_10028954;
extern const char *g_10028970;
extern const char *g_1002898c;
extern const char *g_100289a8;
extern const char *g_100289cc;
extern const char *g_100289e4;
extern const char *g_10028a0c;
extern const char *g_10028a2c;
extern const char *g_10028a48;
extern const char *g_10028a6c;
extern const char *g_100187a0;

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(_LARGE_INTEGER *);
extern "C" double __cdecl CIsqrt(double);

void __fastcall GenerateCodeGenSummary(const CodeGenTimingMap &_Timings, __int64 _Total)
{
    struct TimingInfo {
        tagSYMBOL *sym;
        double time;
    };
    struct TimingInfoLess {
        bool operator()(const TimingInfo &_Left, const TimingInfo &_Right) const
            { return (_Left.time > _Right.time); }
    };

    if (g_103e815c == 0)
        return;

    _LARGE_INTEGER _Freq;
    QueryPerformanceFrequency(&_Freq);
    double _FreqD = (double)_Freq.QuadPart;
    double _Seconds = (double)_Total / _FreqD;

    std::vector<TimingInfo> _Info;
    _Info.reserve(_Timings.size());

    dbprint(g_10028954);

    double _Sum = 0;
    for (CodeGenTimingMap::const_iterator _It = _Timings.begin(); _It != _Timings.end(); ++_It)
        {
        double _Delta = (double)(_It->second.second.QuadPart - _It->second.first.QuadPart);
        double _Time = _Delta / _FreqD;
        _Sum += _Time;
        TimingInfo _Item;
        _Item.sym = _It->first;
        _Item.time = _Time;
        _Info.push_back(_Item);
        }

    std::sort(_Info.begin(), _Info.end(), TimingInfoLess());

    int _Count = (int)_Info.size();
    double _Mean = _Sum / (double)_Count;
    dbprint(g_10028970, _Mean);
    dbprint(g_1002898c, _Seconds);
    dbprint(g_100289a8, _Sum);
    dbprint(g_100289cc, _Sum * real / _Seconds);
    dbprint(g_100289e4, _Mean);

    double _Var = 0;
    for (std::vector<TimingInfo>::const_iterator _It = _Info.begin(); _It != _Info.end(); ++_It)
        _Var += (_It->time - _Mean) * (_It->time - _Mean);
    double _Std = CIsqrt(_Var / (double)_Count);

    int _Outliers = 0;
    for (std::vector<TimingInfo>::const_iterator _It = _Info.begin(); _It != _Info.end(); ++_It)
        if (_It->time - _Mean > _Std * real)
            ++_Outliers;

    if (_Outliers > 0)
        {
        dbprint(g_10028a0c, _Outliers);
        for (std::vector<TimingInfo>::const_iterator _It = _Info.begin(); _It != _Info.end(); ++_It)
            if (_It->time - _Mean > _Std * real)
                dbprint(g_10028a2c, _It->sym, _It->time, _It->sym->field_4);
        }

    int _Excluded = 0;
    double _Rest = 0;
    if (g_MTDependencyGraph)
        {
        for (std::vector<TimingInfo>::const_iterator _It = _Info.begin(); _It != _Info.end(); ++_It)
            if (_It->sym->field_20 & 0x400000)
                {
                ++_Excluded;
                _Rest += _It->time;
                }
        }
    if (_Excluded > 0)
        {
        dbprint(g_10028a48, _Excluded);
        dbprint(g_10028a6c, _Rest);
        }
    dbprint(g_100187a0);
    _Info.clear();
}
