#include "pch.h"
// AvxDetect.cpp
#include <intrin.h>


extern "C" __declspec(dllexport) int __cdecl IsAvx2Supported()
{
    int cpuInfo[4];
    __cpuid(cpuInfo, 0);
    int maxId = cpuInfo[0];
    if (maxId < 1) return 0;

    __cpuid(cpuInfo, 1);
    int ecx = cpuInfo[2];
    bool osxsave = (ecx & (1 << 27)) != 0;
    bool avx = (ecx & (1 << 28)) != 0;
    if (!osxsave || !avx) return 0;

    unsigned long long xcr0 = _xgetbv(0);
    // XMM (bit1) and YMM (bit2) state must be enabled by OS
    if ((xcr0 & 0x6ULL) != 0x6ULL) return 0;

    if (maxId >= 7)
    {
        int info7[4];
        __cpuidex(info7, 7, 0);
        // EBX bit 5 = AVX2
        if ((info7[1] & (1 << 5)) != 0) return 1;
    }
    return 0;
}