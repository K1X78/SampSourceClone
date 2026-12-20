/**
*
* Grabbed by Kevin from http://www.math.keio.ac.jp/~matumoto/cokus.c
* This is the ``Mersenne Twister'' random number generator MT19937, which
* generates pseudorandom integers uniformly distributed in 0..(2^32 - 1)
* starting from any odd seed in 0..(2^32 - 1).  This version is a recode
* by Shawn Cokus (Cokus@math.washington.edu) on March 8, 1998 of a version by
* Takuji Nishimura (who had suggestions from Topher Cooper and Marc Rieffel in
* July-August 1997).
*
* Effectiveness of the recoding (on Goedel2.math.washington.edu, a DEC Alpha
* running OSF/1) using GCC -O3 as a compiler: before recoding: 51.6 sec. to
* generate 300 million random numbers; after recoding: 24.0 sec. for the same
* (i.e., 46.5% of original time), so speed is now about 12.5 million random
* number generations per second on this machine.
*
* According to the URL <http://www.math.keio.ac.jp/~matumoto/emt.html>
* (and paraphrasing a bit in places), the Mersenne Twister is ``designed
* with consideration of the flaws of various existing generators,'' has
* a period of 2^19937 - 1, gives a sequence that is 623-dimensionally
* equidistributed, and ``has passed many stringent tests, including the
* die-hard test of G. Marsaglia and the load test of P. Hellekalek and
* S. Wegenkittl.''  It is efficient in memory usage (typically using 2506
* to 5012 bytes of static data, depending on data type sizes, and the code
* is quite short as well).  It generates random numbers in batches of 624
* at a time, so the caching and pipelining of modern systems is exploited.
* It is also divide- and mod-free.
*
* This library is free software; you can redistribute it and/or modify it
* under the terms of the GNU Library General Public License as published by
* the Free Software Foundation (either version 2 of the License or, at your
* option, any later version). This library is distributed in the hope that
* it will be useful, but WITHOUT ANY WARRANTY, without even the implied
* warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See
* the GNU Library General Public License for more details.  You should have
* received a copy of the GNU Library General Public License along with this
* library; if not, write to the Free Software Foundation, Inc., 59 Temple
* Place, Suite 330, Boston, MA 02111-1307, USA.
*
* The code as Shawn received it included the following notice:
*
*   Copyright (C) 1997 Makoto Matsumoto and Takuji Nishimura. When
*   you use this, send an e-mail to <matumoto@math.keio.ac.jp> with
*   an appropriate reference to your work.
*
* It would be nice to CC: <Cokus@math.washington.edu> when you write.
*/

#include <stdio.h>
#include <stdlib.h>

//
// uint32 must be an unsigned integer type capable of holding at least 32
// bits; exactly 32 should be fastest, but 64 is better on an Alpha with
// GCC at -O3 optimization so try your options and see what's best for you
//

//typedef unsigned int uint32;

#define N        (624)       // length of state vector
#define M        (397)       // a period parameter
#define K        (0x9908B0DFU)      // a magic constant
#define hiBit(u)       ((u) & 0x80000000U)   // mask all but highest   bit of u
#define loBit(u)       ((u) & 0x00000001U)   // mask all but lowest    bit of u
#define loBits(u)      ((u) & 0x7FFFFFFFU)   // mask  the highest   bit of u
#define mixBits(u, v)  (hiBit(u)|loBits(v))  // move hi bit of u to hi bit of v

__declspec(selectany) unsigned int randomMtState[ N + 1 ];     // state vector + 1 extra to not violate ANSI C
__declspec(selectany) unsigned int *randomMtNext;        // next random value is computed from here
static int left = -1; // can *randomMtNext++ this many times before reloading



// 0x00043570
void seedMT( unsigned int seed )   // Defined in cokus_c.c
{
	//
	// We initialize state[0..(N-1)] via the generator
	//
	//  x_new = (69069 * x_old) mod 2^32
	//
	// from Line 15 of Table 1, p. 106, Sec. 3.3.4 of Knuth's
	// _The Art of Computer Programming_, Volume 2, 3rd ed.
	//
	// Notes (SJC): I do not know what the initial state requirements
	// of the Mersenne Twister are, but it seems this seeding generator
	// could be better.  It achieves the maximum period for its modulus
	// (2^30) iff x_initial is odd (p. 20-21, Sec. 3.2.1.2, Knuth); if
	// x_initial can be even, you have sequences like 0, 0, 0, ...;
	// 2^31, 2^31, 2^31, ...; 2^30, 2^30, 2^30, ...; 2^29, 2^29 + 2^31,
	// 2^29, 2^29 + 2^31, ..., etc. so I force seed to be odd below.
	//
	// Even if x_initial is odd, if x_initial is 1 mod 4 then
	//
	//  the   lowest bit of x is always 1,
	//  the  next-to-lowest bit of x is always 0,
	//  the 2nd-from-lowest bit of x alternates   ... 0 1 0 1 0 1 0 1 ... ,
	//  the 3rd-from-lowest bit of x 4-cycles   ... 0 1 1 0 0 1 1 0 ... ,
	//  the 4th-from-lowest bit of x has the 8-cycle ... 0 0 0 1 1 1 1 0 ... ,
	//   ...
	//
	// and if x_initial is 3 mod 4 then
	//
	//  the   lowest bit of x is always 1,
	//  the  next-to-lowest bit of x is always 1,
	//  the 2nd-from-lowest bit of x alternates   ... 0 1 0 1 0 1 0 1 ... ,
	//  the 3rd-from-lowest bit of x 4-cycles   ... 0 0 1 1 0 0 1 1 ... ,
	//  the 4th-from-lowest bit of x has the 8-cycle ... 0 0 1 1 1 1 0 0 ... ,
	//   ...
	//
	// The generator's potency (min. s>=0 with (69069-1)^s = 0 mod 2^32) is
	// 16, which seems to be alright by p. 25, Sec. 3.2.1.3 of Knuth.  It
	// also does well in the dimension 2..5 spectral tests, but it could be
	// better in dimension 6 (Line 15, Table 1, p. 106, Sec. 3.3.4, Knuth).
	//
	// Note that the random number user does not see the values generated
	// here directly since reloadMT() will always munge them first, so maybe
	// none of all of this matters.  In fact, the seed values made here could
	// even be extra-special desirable if the Mersenne Twister theory says
	// so-- that's why the only change I made is to restrict to odd seeds.
	//

	register unsigned int x = ( seed | 1U ) & 0xFFFFFFFFU, *s = randomMtState;
	register int j;

	for ( left = 0, *s++ = x, j = N; --j;
		*s++ = ( x *= 69069U ) & 0xFFFFFFFFU )

		;
}



// 0x000435a0
extern "C" char asm_d_179c2e08c4[];
#pragma comment(linker, "/alternatename:_asm_d_179c2e08c4=?OPEN_CONNECTION_COOKIE_XOR@@3IA") // @0x1013c7c8
extern "C" char asm_d_3c953d5392[];
#pragma comment(linker, "/alternatename:_asm_d_3c953d5392=?randomMtState@@3PAIA") // @0x10156ef0
extern "C" char asm_d_c0a80317eb[];
#pragma comment(linker, "/alternatename:_asm_d_c0a80317eb=?randomMtNext@@3PAIA") // @0x101578b4
extern "C" void asm_f_dddf3a8fe1();
#pragma comment(linker, "/alternatename:_asm_f_dddf3a8fe1=?seedMT@@YAXI@Z")
__declspec(naked) unsigned int reloadMT( void )
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm cmp dword ptr [asm_d_179c2e08c4+36], -1  ; 833decc71310ff
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm mov edi, offset asm_d_3c953d5392  ; bff06e1510
    __asm mov esi, offset asm_d_3c953d5392+8  ; bef86e1510
    __asm _emit 0x7d __asm _emit 0x0d  ; jge 0x100435c4
    __asm _emit 0x68 __asm _emit 0x05 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; push 0x1105
    __asm call asm_f_dddf3a8fe1
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm mov ecx, dword ptr [asm_d_3c953d5392]  ; 8b0df06e1510
    __asm mov eax, dword ptr [asm_d_3c953d5392+4]  ; a1f46e1510
    __asm mov dword ptr [asm_d_179c2e08c4+36], 0x26f  ; c705ecc713106f020000
    __asm mov dword ptr [asm_d_c0a80317eb], offset asm_d_3c953d5392+4  ; c705b4781510f46e1510
    __asm _emit 0xba __asm _emit 0xe3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, 0xe3
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x100435f0
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x8b __asm _emit 0xae __asm _emit 0x2c __asm _emit 0x06 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, dword ptr [esi + 0x62c]
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x33 __asm _emit 0xd9  ; xor ebx, ecx
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and ebx, 0x7ffffffe
    __asm _emit 0x33 __asm _emit 0xd9  ; xor ebx, ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x01  ; and cl, 1
    __asm _emit 0xd1 __asm _emit 0xeb  ; shr ebx, 1
    __asm _emit 0xf6 __asm _emit 0xd9  ; neg cl
    __asm _emit 0x1b __asm _emit 0xc9  ; sbb ecx, ecx
    __asm _emit 0x81 __asm _emit 0xe1 __asm _emit 0xdf __asm _emit 0xb0 __asm _emit 0x08 __asm _emit 0x99  ; and ecx, 0x9908b0df
    __asm _emit 0x33 __asm _emit 0xd9  ; xor ebx, ecx
    __asm _emit 0x33 __asm _emit 0xdd  ; xor ebx, ebp
    __asm _emit 0x89 __asm _emit 0x1f  ; mov dword ptr [edi], ebx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x04  ; add edi, 4
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0x04  ; add esi, 4
    __asm _emit 0x4a  ; dec edx
    __asm _emit 0x75 __asm _emit 0xca  ; jne 0x100435f0
    __asm mov ebx, offset asm_d_3c953d5392  ; bbf06e1510
    __asm _emit 0xbd __asm _emit 0x8c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, 0x18c
    __asm _emit 0x8b __asm _emit 0xd0  ; mov edx, eax
    __asm _emit 0x33 __asm _emit 0xd1  ; xor edx, ecx
    __asm _emit 0x81 __asm _emit 0xe2 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and edx, 0x7ffffffe
    __asm _emit 0x33 __asm _emit 0xd1  ; xor edx, ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x01  ; and cl, 1
    __asm _emit 0xd1 __asm _emit 0xea  ; shr edx, 1
    __asm _emit 0xf6 __asm _emit 0xd9  ; neg cl
    __asm _emit 0x1b __asm _emit 0xc9  ; sbb ecx, ecx
    __asm _emit 0x81 __asm _emit 0xe1 __asm _emit 0xdf __asm _emit 0xb0 __asm _emit 0x08 __asm _emit 0x99  ; and ecx, 0x9908b0df
    __asm _emit 0x33 __asm _emit 0xd1  ; xor edx, ecx
    __asm _emit 0x33 __asm _emit 0x13  ; xor edx, dword ptr [ebx]
    __asm _emit 0x89 __asm _emit 0x17  ; mov dword ptr [edi], edx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x04  ; add edi, 4
    __asm _emit 0x83 __asm _emit 0xc3 __asm _emit 0x04  ; add ebx, 4
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0x04  ; add esi, 4
    __asm _emit 0x4d  ; dec ebp
    __asm _emit 0x75 __asm _emit 0xcd  ; jne 0x10043630
    __asm mov esi, dword ptr [asm_d_3c953d5392]  ; 8b35f06e1510
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x33 __asm _emit 0xc1  ; xor eax, ecx
    __asm _emit 0x25 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and eax, 0x7ffffffe
    __asm _emit 0x33 __asm _emit 0xc1  ; xor eax, ecx
    __asm _emit 0xd1 __asm _emit 0xe8  ; shr eax, 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x01  ; and cl, 1
    __asm _emit 0xf6 __asm _emit 0xd9  ; neg cl
    __asm _emit 0x8b __asm _emit 0xd6  ; mov edx, esi
    __asm _emit 0x1b __asm _emit 0xc9  ; sbb ecx, ecx
    __asm _emit 0x81 __asm _emit 0xe1 __asm _emit 0xdf __asm _emit 0xb0 __asm _emit 0x08 __asm _emit 0x99  ; and ecx, 0x9908b0df
    __asm _emit 0x33 __asm _emit 0xc1  ; xor eax, ecx
    __asm _emit 0x33 __asm _emit 0x03  ; xor eax, dword ptr [ebx]
    __asm _emit 0x89 __asm _emit 0x07  ; mov dword ptr [edi], eax
    __asm _emit 0x8b __asm _emit 0xc2  ; mov eax, edx
    __asm _emit 0xc1 __asm _emit 0xe8 __asm _emit 0x0b  ; shr eax, 0xb
    __asm _emit 0x33 __asm _emit 0xd0  ; xor edx, eax
    __asm _emit 0x8b __asm _emit 0xca  ; mov ecx, edx
    __asm _emit 0x81 __asm _emit 0xe1 __asm _emit 0xad __asm _emit 0x58 __asm _emit 0x3a __asm _emit 0xff  ; and ecx, 0xff3a58ad
    __asm _emit 0xc1 __asm _emit 0xe1 __asm _emit 0x07  ; shl ecx, 7
    __asm _emit 0x33 __asm _emit 0xd1  ; xor edx, ecx
    __asm _emit 0x8b __asm _emit 0xc2  ; mov eax, edx
    __asm _emit 0x25 __asm _emit 0x8c __asm _emit 0xdf __asm _emit 0xff __asm _emit 0xff  ; and eax, 0xffffdf8c
    __asm _emit 0xc1 __asm _emit 0xe0 __asm _emit 0x0f  ; shl eax, 0xf
    __asm _emit 0x33 __asm _emit 0xd0  ; xor edx, eax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xc2  ; mov eax, edx
    __asm _emit 0xc1 __asm _emit 0xe8 __asm _emit 0x12  ; shr eax, 0x12
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x33 __asm _emit 0xc2  ; xor eax, edx
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0xc3  ; ret 
}



// 0x000436c0
unsigned int randomMT( void )
{
	unsigned int y;

	if ( --left < 0 )
		return ( reloadMT() );

	y = *randomMtNext++;

	y ^= ( y >> 11 );

	y ^= ( y << 7 ) & 0x9D2C5680U;

	y ^= ( y << 15 ) & 0xEFC60000U;

	return ( y ^ ( y >> 18 ) );

	// This change made so the value returned is in the same range as what rand() returns
	// return(y ^ (y >> 18)) % 32767;
}


// 0x00043710
float frandomMT( void )
{
	return ( float ) ( ( double ) randomMT() / 4294967296.0 );
}

/*
int main(void)
{
int j;

// you can seed with any uint32, but the best are odds in 0..(2^32 - 1)

seedMT(4357U);

// print the first 2,002 random numbers seven to a line as an example

for(j=0; j<2002; j++)
printf(" %10lu%s", (unsigned int) randomMT(), (j%7)==6 ? "\n" : "");

return(EXIT_SUCCESS);
}

*/

