/* Force-included by the Visual C++ 2003 build of samp.dll: the C++11 spellings
   the clone's sources use that the 2003 compiler lacks, and the 32-bit time
   names its runtime spells without the suffix. */
#pragma once
#define VC71_CAT2(a, b) a##b
#define VC71_CAT(a, b) VC71_CAT2(a, b)
#define static_assert(e, m) typedef char VC71_CAT(vc71_static_assert_, __LINE__)[(e) ? 1 : -1]
#define nullptr 0
#define override
#define constexpr const
#define _WINSOCK_DEPRECATED_NO_WARNINGS
typedef long __time32_t;
#define _localtime32 localtime
#define _time32 time
#define vsnprintf _vsnprintf
#ifndef __cplusplus
/* the Windows SDK headers use the C99 keyword */
#define inline __inline
#endif
