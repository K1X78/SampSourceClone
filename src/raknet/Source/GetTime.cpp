/// \file
///
/// This file is part of RakNet Copyright 2003 Kevin Jenkins.
///
/// Usage of RakNet is subject to the appropriate license agreement.
/// Creative Commons Licensees are subject to the
/// license found at
/// http://creativecommons.org/licenses/by-nc/2.5/
/// Single application licensees are subject to the license found at
/// http://www.rakkarsoft.com/SingleApplicationLicense.html
/// Custom license users are subject to the terms therein.
/// GPL license users are subject to the GNU General Public
/// License as published by the Free
/// Software Foundation; either version 2 of the License, or (at your
/// option) any later version.

#include "GetTime.h"
#ifdef _COMPATIBILITY_1
#include "Compatibility1Includes.h" // Developers of a certain platform will know what to do here.
#elif defined(_WIN32)
#include <windows.h>
#elif defined(_COMPATIBILITY_2)
#include "Compatibility2Includes.h"
#include <sys/time.h>
#include <unistd.h>
#else
#include <sys/time.h>
#include <unistd.h>
#endif

__declspec(selectany) bool getTimeInitialized=false;
#ifdef _WIN32
__declspec(selectany) LARGE_INTEGER getTimeFrequency;
#else
static timeval tp, initialTime;
#endif


// 0x0002e7f0
RakNetTime RakNet::GetTime( void )
{
	if ( getTimeInitialized == false )
	{
#ifdef _WIN32
		QueryPerformanceFrequency( &getTimeFrequency );
		// The original code shifted right 10 bits
		//counts = getTimeFrequency.QuadPart >> 10;
		// It gives the wrong value since 2^10 is not 1000
	//	counts = getTimeFrequency.QuadPart;// / 1000;
#else
		gettimeofday( &initialTime, 0 );
#endif
		
		getTimeInitialized = true;
	}
	
#ifdef _WIN32
	LARGE_INTEGER PerfVal;
	
	QueryPerformanceCounter( &PerfVal );
	
	return (RakNetTime)(PerfVal.QuadPart*1000 / getTimeFrequency.QuadPart);
#else
	gettimeofday( &tp, 0 );
	
	// Seconds to ms and microseconds to ms
	return ( tp.tv_sec - initialTime.tv_sec ) * 1000 + ( tp.tv_usec - initialTime.tv_usec ) / 1000;
	
#endif
}



// 0x0002e850
RakNetTimeNS RakNet::GetTimeNS( void )
{
	if ( getTimeInitialized == false )
	{
#ifdef _WIN32
		QueryPerformanceFrequency( &getTimeFrequency );
		// The original code shifted right 10 bits
		//counts = getTimeFrequency.QuadPart >> 10;
		// It gives the wrong value since 2^10 is not 1000
		//	counts = getTimeFrequency.QuadPart;// / 1000;
#else
		gettimeofday( &initialTime, 0 );
#endif

		getTimeInitialized = true;
	}

#ifdef _WIN32
	LARGE_INTEGER PerfVal;

	QueryPerformanceCounter( &PerfVal );

	__int64 quotient, remainder;
	quotient=((PerfVal.QuadPart*1000) / getTimeFrequency.QuadPart);
	remainder=((PerfVal.QuadPart*1000) % getTimeFrequency.QuadPart);
	//return (PerfVal.QuadPart*1000 / (getTimeFrequency.QuadPart/1000));
	return quotient*1000 + (remainder*1000 / getTimeFrequency.QuadPart);

#else
	gettimeofday( &tp, 0 );

	return ( tp.tv_sec - initialTime.tv_sec ) * (RakNetTimeNS) 1000000 + ( tp.tv_usec - initialTime.tv_usec );

#endif
}
