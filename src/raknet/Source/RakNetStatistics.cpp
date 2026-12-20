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

#include "RakNetStatistics.h"
#include <stdio.h> // sprintf
#include "BitStream.h" // BITS_TO_BYTES
#include "GetTime.h"

#ifdef SAMP_RAKNET_CLIENT
// samp.dll gives these external linkage
__declspec(selectany) unsigned lastSampleTime;
__declspec(selectany) unsigned __int64 lastSentBits;
__declspec(selectany) unsigned __int64 lastReceivedBits;
#define STATISTICS_PACKETLOSS( s ) ( 100.0f * ( float ) ( s )->messagesTotalBitsResent / ( float ) ( s )->totalBitsSent )
#else
static unsigned lastSampleTime;
static unsigned __int64 lastSentBits;
static unsigned __int64 lastReceivedBits;
#define STATISTICS_PACKETLOSS( s ) ( double ) ( ( long double ) ( s )->messagesTotalBitsResent * 100.0L / ( long double ) ( s )->totalBitsSent )
#endif


// 0x000360d0
extern "C" char asm_d_216f1adfd2[];
#pragma comment(linker, "/alternatename:_asm_d_216f1adfd2=__real@41f0000000000000") // @0x1011a920
// 0x0011a1a0
extern __declspec(selectany) const char asm_d_292c3e33b0[272] = "Messages in Send buffer: %u\x0a""Messages sent: %u\x0a""Bytes sent: %u\x0a""Acks sent: %u\x0a""Acks in send buffer: %u\x0a""Messages waiting for ack: %u\x0a""Messages resent: %u\x0a""Bytes resent: %u\x0a""Packetloss: %.1f%%\x0a""Messages received: %u\x0a""Bytes received: %u\x0a""Acks received: %u\x0a""Duplicate acks received: %u\x0a""";
extern "C" char asm_d_2e431c75f9[];
#pragma comment(linker, "/alternatename:_asm_d_2e431c75f9=?g_pedParachuteOne@@3NB") // @0x1011a928
extern "C" char asm_d_3b19572460[];
#pragma comment(linker, "/alternatename:_asm_d_3b19572460=?lastSampleTime@@3IA") // @0x10156bf8
extern "C" char asm_d_3dc66690d4[];
#pragma comment(linker, "/alternatename:_asm_d_3dc66690d4=?lastSentBits@@3_KA") // @0x10156c00
extern "C" char asm_d_6184b689b5[];
#pragma comment(linker, "/alternatename:_asm_d_6184b689b5=__real@3f50624dd2f1a9fc") // @0x1011a930
extern "C" char asm_d_6380d5f4c0[];
#pragma comment(linker, "/alternatename:_asm_d_6380d5f4c0=?lastReceivedBits@@3_KA") // @0x10156c08
extern "C" char asm_d_6635b99bf2[];
#pragma comment(linker, "/alternatename:_asm_d_6635b99bf2=__real@42c80000") // @0x101181a4
extern "C" char asm_d_7573846430[];
#pragma comment(linker, "/alternatename:_asm_d_7573846430=__real@3a83126f") // @0x10118130
extern "C" char asm_d_781c56c489[];
#pragma comment(linker, "/alternatename:_asm_d_781c56c489=__real@4f800000") // @0x1011a7ac
// 0x0011a7b0
extern __declspec(selectany) const char asm_d_ce04b0d3b9[361] = "Messages in Send buffer: %u\x0a""Messages sent: %u\x0a""Bytes sent: %u\x0a""Acks sent: %u\x0a""Acks in send buffer: %u\x0a""Messages waiting for ack: %u\x0a""Messages resent: %u\x0a""Bytes resent: %u\x0a""Packetloss: %.1f%%\x0a""Messages received: %u\x0a""Bytes received: %u\x0a""Acks received: %u\x0a""Duplicate acks received: %u\x0a""Inst. KBits per second: %.1f\x0a""KBits per second sent: %.1f\x0a""KBits per second received: %.1f\x0a""";
// 0x0011a938
extern __declspec(selectany) const char asm_d_d216e71a72[42] = "stats is a NULL pointer in statsToString\x0a""";
// 0x0011a2b0
extern __declspec(selectany) const char asm_d_f66e685288[1273] = "Bytes sent:\x09""\x09""\x09""\x09""%u\x0a""Messages in send buffer:\x09""\x09""SP:%u HP:%u MP:%u LP:%u\x0a""Messages sent:\x09""\x09""\x09""\x09""SP:%u HP:%u MP:%u LP:%u\x0a""Message data bytes sent:\x09""\x09""SP:%u HP:%u MP:%u LP:%u\x0a""Message header bytes sent:\x09""\x09""SP:%u HP:%u MP:%u LP:%u\x0a""Message total bytes sent:\x09""\x09""SP:%u HP:%u MP:%u LP:%u\x0a""Bytes received:\x09""\x09""\x09""\x09""Ttl:%u Good:%u Bad:%u\x0a""Packets received:\x09""\x09""\x09""Ttl:%u Good:%u Bad:%u\x0a""Acks received:\x09""\x09""\x09""\x09""Ttl:%u Good:%u Dup:%u\x0a""Messages received:\x09""\x09""\x09""Total:%u Valid:%u Invalid:%u Dup:%u\x0a""Packetloss:\x09""\x09""\x09""\x09""%.1f%%\x0a""Packets sent:\x09""\x09""\x09""\x09""%u\x0a""Acks sent:\x09""\x09""\x09""\x09""%u\x0a""Acks in send buffer:\x09""\x09""\x09""%u\x0a""Messages waiting for ack:\x09""\x09""%u\x0a""Ack bytes sent:\x09""\x09""\x09""\x09""%u\x0a""Sent packets containing only acks:\x09""%u\x0a""Sent packets w/only acks and resends:\x09""%u\x0a""Reliable messages resent:\x09""\x09""%u\x0a""Reliable message data bytes resent:\x09""%u\x0a""Reliable message header bytes resent:\x09""%u\x0a""Reliable message total bytes resent:\x09""%u\x0a""Number of messages split:\x09""\x09""%u\x0a""Number of messages unsplit:\x09""\x09""%u\x0a""Message splits performed:\x09""\x09""%u\x0a""Additional encryption bytes:\x09""\x09""%u\x0a""Sequenced messages out of order:\x09""%u\x0a""Sequenced messages in order:\x09""\x09""%u\x0a""Ordered messages out of order:\x09""\x09""%u\x0a""Ordered messages in of order:\x09""\x09""%u\x0a""Split messages waiting for reassembly:\x09""%u\x0a""Messages in internal output queue:\x09""%u\x0a""Inst KBits per second:\x09""\x09""\x09""%.1f\x0a""Elapsed time (sec):\x09""\x09""\x09""%.1f\x0a""KBits per second sent:\x09""\x09""\x09""%.1f\x0a""KBits per second received:\x09""\x09""%.1f\x0a""";
extern "C" void asm_f_88d60e8259();
#pragma comment(linker, "/alternatename:_asm_f_88d60e8259=_sprintf")
extern "C" void asm_f_b62c53ba44();
#pragma comment(linker, "/alternatename:_asm_f_b62c53ba44=?GetTime@RakNet@@YAIXZ")
__declspec(naked) void StatisticsToString(RakNetStatisticsStruct* s,char* buffer,int verbosityLevel)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x54  ; sub esp, 0x54
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x75 __asm _emit 0x08  ; mov esi, dword ptr [ebp + 8]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x75 __asm _emit 0x18  ; jne 0x100360fb
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x0c  ; mov eax, dword ptr [ebp + 0xc]
    __asm push offset asm_d_d216e71a72  ; 6838a91110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_88d60e8259
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x10  ; mov eax, dword ptr [ebp + 0x10]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x32 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10036339
    __asm call asm_f_b62c53ba44
    __asm mov ecx, dword ptr [asm_d_3b19572460]  ; 8b0df86b1510
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x10036122
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x10c]
    __asm mov dword ptr [asm_d_3b19572460], ecx  ; 890df86b1510
    __asm _emit 0x2b __asm _emit 0xc1  ; sub eax, ecx
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0xb8]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fild dword ptr [esp + 0x10]
    __asm mov eax, dword ptr [asm_d_3dc66690d4]  ; a1006c1510
    __asm _emit 0x2b __asm _emit 0xc8  ; sub ecx, eax
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm fmul qword ptr [asm_d_6184b689b5]  ; dc0d30a91110
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ecx
    __asm fdivr qword ptr [asm_d_2e431c75f9]  ; dc3d28a91110
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fild dword ptr [esp + 0x10]
    __asm _emit 0x7d __asm _emit 0x06  ; jge 0x10036157
    __asm fadd qword ptr [asm_d_216f1adfd2]  ; dc0520a91110
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xd8]
    __asm _emit 0xd8 __asm _emit 0xc9  ; fmul st(1)
    __asm sub edx, dword ptr [asm_d_6380d5f4c0]  ; 2b15086c1510
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x50  ; fstp qword ptr [esp + 0x50]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fild dword ptr [esp + 0x10]
    __asm _emit 0x7d __asm _emit 0x06  ; jge 0x1003617b
    __asm fadd qword ptr [asm_d_216f1adfd2]  ; dc0520a91110
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0xb8]
    __asm _emit 0xd8 __asm _emit 0xc9  ; fmul st(1)
    __asm mov dword ptr [asm_d_3dc66690d4], eax  ; a3006c1510
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0xbc]
    __asm mov dword ptr [asm_d_3dc66690d4+4], ecx  ; 890d046c1510
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x58  ; fstp qword ptr [esp + 0x58]
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xd8]
    __asm mov dword ptr [asm_d_6380d5f4c0], edx  ; 8915086c1510
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0xdc]
    __asm mov dword ptr [asm_d_6380d5f4c0+4], eax  ; a30c6c1510
    __asm call asm_f_b62c53ba44
    __asm _emit 0xdd __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x58  ; fld qword ptr [esp + 0x58]
    __asm fmul qword ptr [asm_d_6184b689b5]  ; dc0d30a91110
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x18  ; sub esp, 0x18
    __asm mov dword ptr [asm_d_3b19572460], eax  ; a3f86b1510
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xbc]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xd8]
    __asm _emit 0xdd __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68  ; fld qword ptr [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x5c  ; mov dword ptr [esp + 0x5c], edi
    __asm fmul qword ptr [asm_d_6184b689b5]  ; dc0d30a91110
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xec __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xec]
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x98]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x94]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xb8]
    __asm _emit 0xdd __asm _emit 0x86 __asm _emit 0x04 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fld qword ptr [esi + 0x104]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x60  ; mov dword ptr [esp + 0x60], eax
    __asm fmul qword ptr [asm_d_6184b689b5]  ; dc0d30a91110
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], edx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x38], 0
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xe8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xe8]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xe0]
    __asm _emit 0x03 __asm _emit 0xfb  ; add edi, ebx
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xe4]
    __asm _emit 0x13 __asm _emit 0x9e __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; adc ebx, dword ptr [esi + 0xdc]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xf4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xf4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xf8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xf8]
    __asm _emit 0x03 __asm _emit 0xfb  ; add edi, ebx
    __asm _emit 0x03 __asm _emit 0xbe __asm _emit 0xf0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add edi, dword ptr [esi + 0xf0]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xf9  ; mov edi, ecx
    __asm _emit 0x8b __asm _emit 0xd9  ; mov ebx, ecx
    __asm _emit 0x81 __asm _emit 0xe7 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and edi, 0x7fffffff
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and ebx, 0x80000000
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x74  ; mov dword ptr [esp + 0x74], edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x6c  ; mov edi, dword ptr [esp + 0x6c]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x78  ; fild qword ptr [esp + 0x78]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x7c  ; mov dword ptr [esp + 0x7c], ebx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x78 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x78], 0
    __asm _emit 0x8b __asm _emit 0xdf  ; mov ebx, edi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x5c  ; mov dword ptr [esp + 0x5c], ebx
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x78  ; fild qword ptr [esp + 0x78]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x54  ; mov dword ptr [esp + 0x54], ebx
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and ebx, 0x7fffffff
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x5c  ; mov dword ptr [esp + 0x5c], ebx
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0x8b __asm _emit 0xdf  ; mov ebx, edi
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and ebx, 0x80000000
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x54  ; mov dword ptr [esp + 0x54], ebx
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x07  ; add eax, 7
    __asm fmul dword ptr [asm_d_6635b99bf2]  ; d80da4811110
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x58  ; fild qword ptr [esp + 0x58]
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x50  ; fild qword ptr [esp + 0x50]
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0xde __asm _emit 0xf9  ; fdivp st(1)
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x8b __asm _emit 0x5e __asm _emit 0x14  ; mov ebx, dword ptr [esi + 0x14]
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc8 __asm _emit 0x03  ; shrd eax, ecx, 3
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x9c]
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x88]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x78  ; mov ecx, dword ptr [esi + 0x78]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x74  ; mov eax, dword ptr [esi + 0x74]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x83 __asm _emit 0xd7 __asm _emit 0x00  ; adc edi, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xfa __asm _emit 0x03  ; shrd edx, edi, 3
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x18  ; mov eax, dword ptr [esi + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x0c  ; mov edx, dword ptr [esi + 0xc]
    __asm _emit 0x03 __asm _emit 0xc8  ; add ecx, eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x08  ; mov eax, dword ptr [esi + 8]
    __asm _emit 0xc1 __asm _emit 0xef __asm _emit 0x03  ; shr edi, 3
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x10  ; mov edi, dword ptr [esi + 0x10]
    __asm _emit 0x03 __asm _emit 0xcb  ; add ecx, ebx
    __asm _emit 0x8b __asm _emit 0x5e __asm _emit 0x04  ; mov ebx, dword ptr [esi + 4]
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x0c  ; mov eax, dword ptr [ebp + 0xc]
    __asm _emit 0x03 __asm _emit 0xcf  ; add ecx, edi
    __asm _emit 0x8b __asm _emit 0x3e  ; mov edi, dword ptr [esi]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x03 __asm _emit 0xd3  ; add edx, ebx
    __asm _emit 0x03 __asm _emit 0xd7  ; add edx, edi
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_ce04b0d3b9  ; 68b0a71110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_88d60e8259
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x58  ; add esp, 0x58
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x02  ; cmp eax, 2
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x5b __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1003689d
    __asm call asm_f_b62c53ba44
    __asm _emit 0x2b __asm _emit 0x86 __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [esi + 0x10c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fild dword ptr [esp + 0x10]
    __asm _emit 0x7d __asm _emit 0x06  ; jge 0x1003635f
    __asm fadd dword ptr [asm_d_781c56c489]  ; d805aca71110
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x68  ; mov edi, dword ptr [esi + 0x68]
    __asm fmul dword ptr [asm_d_7573846430]  ; d80d30811110
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], edi
    __asm fld qword ptr [asm_d_2e431c75f9]  ; dd0528a91110
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x6c  ; mov edi, dword ptr [esi + 0x6c]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], edi
    __asm _emit 0xd8 __asm _emit 0xf1  ; fdiv st(1)
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x60  ; mov edi, dword ptr [esi + 0x60]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x64  ; mov edi, dword ptr [esi + 0x64]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x58  ; mov edi, dword ptr [esi + 0x58]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x5c  ; mov edi, dword ptr [esi + 0x5c]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x50  ; mov edi, dword ptr [esi + 0x50]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x54  ; mov edi, dword ptr [esi + 0x54]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x48  ; mov edi, dword ptr [esi + 0x48]
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xd8]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x48  ; mov dword ptr [esp + 0x48], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x4c  ; mov edi, dword ptr [esi + 0x4c]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x4c  ; mov dword ptr [esp + 0x4c], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x40  ; mov edi, dword ptr [esi + 0x40]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x44  ; mov edi, dword ptr [esi + 0x44]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x3c  ; mov dword ptr [esp + 0x3c], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x38  ; mov edi, dword ptr [esi + 0x38]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x3c  ; mov edi, dword ptr [esi + 0x3c]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x30  ; mov edi, dword ptr [esi + 0x30]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x34  ; mov edi, dword ptr [esi + 0x34]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x50  ; mov dword ptr [esp + 0x50], ebx
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xdc]
    __asm _emit 0x8b __asm _emit 0xdf  ; mov ebx, edi
    __asm _emit 0x81 __asm _emit 0xe7 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and edi, 0x7fffffff
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x54  ; mov dword ptr [esp + 0x54], edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xb8]
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and ebx, 0x80000000
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x50  ; fild qword ptr [esp + 0x50]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x20  ; sub esp, 0x20
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x8c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x8c]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x74  ; mov dword ptr [esp + 0x74], ebx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x70], 0
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x70  ; fild qword ptr [esp + 0x70]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x70  ; mov dword ptr [esp + 0x70], edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xbc]
    __asm _emit 0x8b __asm _emit 0xdf  ; mov ebx, edi
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0x81 __asm _emit 0xe7 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and edi, 0x7fffffff
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x74  ; mov dword ptr [esp + 0x74], edi
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and ebx, 0x80000000
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x90]
    __asm _emit 0xd8 __asm _emit 0xc9  ; fmul st(1)
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0xe0]
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0x100]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x78  ; mov dword ptr [esp + 0x78], ecx
    __asm fmul qword ptr [asm_d_6184b689b5]  ; dc0d30a91110
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0xe4]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp qword ptr [esp + 0x18]
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x70  ; fild qword ptr [esp + 0x70]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x74  ; mov dword ptr [esp + 0x74], ebx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x70], 0
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x70  ; fild qword ptr [esp + 0x70]
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0xd8 __asm _emit 0xc9  ; fmul st(1)
    __asm fmul qword ptr [asm_d_6184b689b5]  ; dc0d30a91110
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0xdd __asm _emit 0x86 __asm _emit 0x04 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fld qword ptr [esi + 0x104]
    __asm fmul qword ptr [asm_d_6184b689b5]  ; dc0d30a91110
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xfc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xfc]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xcc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xcc]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xc8]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xc4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xc4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xc0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xc0]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xb0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xb0]
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xb4]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xa8]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xa0]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xa4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0x94]
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0x98]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esp + 0xa8]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0x94]
    __asm _emit 0x2b __asm _emit 0xfb  ; sub edi, ebx
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0x98]
    __asm _emit 0x1b __asm _emit 0xda  ; sbb ebx, edx
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esp + 0xb4]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, 0
    __asm _emit 0x13 __asm _emit 0xd3  ; adc edx, ebx
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xd7 __asm _emit 0x03  ; shrd edi, edx, 3
    __asm _emit 0xc1 __asm _emit 0xea __asm _emit 0x03  ; shr edx, 3
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x88]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0x80]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x84]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x70  ; mov edx, dword ptr [esi + 0x70]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x7c  ; mov edx, dword ptr [esi + 0x7c]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x13 __asm _emit 0xfb  ; adc edi, ebx
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xfa __asm _emit 0x03  ; shrd edx, edi, 3
    __asm _emit 0xc1 __asm _emit 0xef __asm _emit 0x03  ; shr edi, 3
    __asm _emit 0x57  ; push edi
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x9c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x78  ; mov edx, dword ptr [esi + 0x78]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x74  ; mov edx, dword ptr [esi + 0x74]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xac]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x94]
    __asm _emit 0x89 __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xe0], edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x98]
    __asm _emit 0x8b __asm _emit 0xfa  ; mov edi, edx
    __asm _emit 0x81 __asm _emit 0xe2 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and edx, 0x7fffffff
    __asm _emit 0x89 __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xe4], edx
    __asm _emit 0xdf __asm _emit 0xac __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fild qword ptr [esp + 0xe0]
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xb8]
    __asm _emit 0x81 __asm _emit 0xe7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and edi, 0x80000000
    __asm _emit 0x89 __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xe4], edi
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xe0], ebx
    __asm _emit 0xdf __asm _emit 0xac __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fild qword ptr [esp + 0xe0]
    __asm _emit 0x89 __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xe0], edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xbc]
    __asm _emit 0x8b __asm _emit 0xfa  ; mov edi, edx
    __asm _emit 0x81 __asm _emit 0xe7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and edi, 0x80000000
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0x81 __asm _emit 0xe2 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and edx, 0x7fffffff
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0x89 __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xe4], edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xf8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xf8]
    __asm fmul dword ptr [asm_d_6635b99bf2]  ; d80da4811110
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0xdf __asm _emit 0xac __asm _emit 0x24 __asm _emit 0xe8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fild qword ptr [esp + 0xe8]
    __asm _emit 0x89 __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0xec __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xec], edi
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0xe8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xe8], ebx
    __asm _emit 0xdf __asm _emit 0xac __asm _emit 0x24 __asm _emit 0xe8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fild qword ptr [esp + 0xe8]
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xf4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xf4]
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xf0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xf0]
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0xde __asm _emit 0xf9  ; fdivp st(1)
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x03 __asm _emit 0xdf  ; add ebx, edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xe8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xe8]
    __asm _emit 0x03 __asm _emit 0xda  ; add ebx, edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xec __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xec]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x03 __asm _emit 0xfa  ; add edi, edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xd4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xd4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xd0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xd0]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x03 __asm _emit 0xfa  ; add edi, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xdc]
    __asm _emit 0x8b __asm _emit 0xd0  ; mov edx, eax
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x8b __asm _emit 0xf9  ; mov edi, ecx
    __asm _emit 0x83 __asm _emit 0xd7 __asm _emit 0x00  ; adc edi, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xfa __asm _emit 0x03  ; shrd edx, edi, 3
    __asm _emit 0xc1 __asm _emit 0xef __asm _emit 0x03  ; shr edi, 3
    __asm _emit 0x57  ; push edi
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xd8]
    __asm _emit 0x8b __asm _emit 0xfa  ; mov edi, edx
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x13 __asm _emit 0x8e __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; adc ecx, dword ptr [esi + 0xdc]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x07  ; add eax, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc8 __asm _emit 0x03  ; shrd eax, ecx, 3
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x110]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x110]
    __asm _emit 0x8b __asm _emit 0xd0  ; mov edx, eax
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x8b __asm _emit 0xf9  ; mov edi, ecx
    __asm _emit 0x83 __asm _emit 0xd7 __asm _emit 0x00  ; adc edi, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xfa __asm _emit 0x03  ; shrd edx, edi, 3
    __asm _emit 0xc1 __asm _emit 0xef __asm _emit 0x03  ; shr edi, 3
    __asm _emit 0x57  ; push edi
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x108]
    __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esp + 0x10c]
    __asm _emit 0x8b __asm _emit 0xfa  ; mov edi, edx
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0xf0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esp + 0xf0]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0xf0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esp + 0xf0]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esp + 0x100]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esp + 0x100]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esp + 0x138]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esp + 0x138]
    __asm _emit 0x2b __asm _emit 0xc7  ; sub eax, edi
    __asm _emit 0x1b __asm _emit 0xcb  ; sbb ecx, ebx
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x07  ; add eax, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc8 __asm _emit 0x03  ; shrd eax, ecx, 3
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x2b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub edx, dword ptr [esp + 0x130]
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
    __asm _emit 0x1b __asm _emit 0xc8  ; sbb ecx, eax
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xca __asm _emit 0x03  ; shrd edx, ecx, 3
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x10c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x2b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub ecx, dword ptr [esp + 0x120]
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x124]
    __asm _emit 0x89 __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x158], ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x1b __asm _emit 0xca  ; sbb ecx, edx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x158]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xca __asm _emit 0x03  ; shrd edx, ecx, 3
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x12c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x120]
    __asm _emit 0x2b __asm _emit 0xd1  ; sub edx, ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x89 __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x160], edx
    __asm _emit 0x1b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sbb ecx, dword ptr [esp + 0x134]
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x160]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xca __asm _emit 0x03  ; shrd edx, ecx, 3
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x144]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x07  ; add ecx, 7
    __asm _emit 0x83 __asm _emit 0xd0 __asm _emit 0x00  ; adc eax, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc1 __asm _emit 0x03  ; shrd ecx, eax, 3
    __asm _emit 0xc1 __asm _emit 0xe8 __asm _emit 0x03  ; shr eax, 3
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x13c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x144]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x07  ; add eax, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc8 __asm _emit 0x03  ; shrd eax, ecx, 3
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x150]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x150]
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x14  ; mov edx, dword ptr [esi + 0x14]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x07  ; add eax, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc8 __asm _emit 0x03  ; shrd eax, ecx, 3
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x18  ; mov ecx, dword ptr [esi + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x10  ; mov eax, dword ptr [esi + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x0c  ; mov ecx, dword ptr [esi + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x08  ; mov edx, dword ptr [esi + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xb8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0xbc]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x83 __asm _emit 0xd0 __asm _emit 0x00  ; adc eax, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc2 __asm _emit 0x03  ; shrd edx, eax, 3
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x0c  ; mov ecx, dword ptr [ebp + 0xc]
    __asm _emit 0xc1 __asm _emit 0xe8 __asm _emit 0x03  ; shr eax, 3
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_f66e685288  ; 68b0a21110
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_88d60e8259
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x160
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x04  ; cmp eax, 4
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x45 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100369eb
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xbc]
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xd8]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x54  ; mov dword ptr [esp + 0x54], edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xec __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xec]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xe8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xe8]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xe0]
    __asm _emit 0x03 __asm _emit 0xfb  ; add edi, ebx
    __asm _emit 0x8b __asm _emit 0x9e __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esi + 0xe4]
    __asm _emit 0x13 __asm _emit 0x9e __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; adc ebx, dword ptr [esi + 0xdc]
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x98]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x07  ; add edi, 7
    __asm _emit 0x83 __asm _emit 0xd3 __asm _emit 0x00  ; adc ebx, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xdf __asm _emit 0x03  ; shrd edi, ebx, 3
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x94]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0xf8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + 0xf8]
    __asm _emit 0xc1 __asm _emit 0xeb __asm _emit 0x03  ; shr ebx, 3
    __asm _emit 0x03 __asm _emit 0xbe __asm _emit 0xf4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add edi, dword ptr [esi + 0xf4]
    __asm _emit 0x03 __asm _emit 0xbe __asm _emit 0xf0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add edi, dword ptr [esi + 0xf0]
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0xb8]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xf9  ; mov edi, ecx
    __asm _emit 0x8b __asm _emit 0xd9  ; mov ebx, ecx
    __asm _emit 0x81 __asm _emit 0xe7 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and edi, 0x7fffffff
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68  ; mov dword ptr [esp + 0x68], eax
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and ebx, 0x80000000
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x64  ; mov edi, dword ptr [esp + 0x64]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x48  ; mov dword ptr [esp + 0x48], edx
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x68  ; fild qword ptr [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm _emit 0x8b __asm _emit 0xdf  ; mov ebx, edi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x4c  ; mov dword ptr [esp + 0x4c], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], ebx
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0x7f  ; and ebx, 0x7fffffff
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x68], 0
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x4c  ; mov dword ptr [esp + 0x4c], ebx
    __asm _emit 0x8b __asm _emit 0xdf  ; mov ebx, edi
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x68  ; fild qword ptr [esp + 0x68]
    __asm _emit 0x81 __asm _emit 0xe3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80  ; and ebx, 0x80000000
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], ebx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x40], 0
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0x8b __asm _emit 0x5e __asm _emit 0x10  ; mov ebx, dword ptr [esi + 0x10]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x07  ; add eax, 7
    __asm _emit 0x83 __asm _emit 0xd1 __asm _emit 0x00  ; adc ecx, 0
    __asm fmul dword ptr [asm_d_6635b99bf2]  ; d80da4811110
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xc8 __asm _emit 0x03  ; shrd eax, ecx, 3
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x50  ; fild qword ptr [esp + 0x50]
    __asm _emit 0xdf __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x48  ; fild qword ptr [esp + 0x48]
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x03  ; shr ecx, 3
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x9c]
    __asm _emit 0xde __asm _emit 0xc1  ; faddp st(1)
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x07  ; add edx, 7
    __asm _emit 0x83 __asm _emit 0xd7 __asm _emit 0x00  ; adc edi, 0
    __asm _emit 0x0f __asm _emit 0xac __asm _emit 0xfa __asm _emit 0x03  ; shrd edx, edi, 3
    __asm _emit 0xde __asm _emit 0xf9  ; fdivp st(1)
    __asm _emit 0xc1 __asm _emit 0xef __asm _emit 0x03  ; shr edi, 3
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x88]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x78  ; mov eax, dword ptr [esi + 0x78]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x74  ; mov ecx, dword ptr [esi + 0x74]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x14  ; mov eax, dword ptr [esi + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x18  ; mov ecx, dword ptr [esi + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x1c  ; mov edx, dword ptr [esi + 0x1c]
    __asm _emit 0x03 __asm _emit 0xd1  ; add edx, ecx
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x03 __asm _emit 0xd3  ; add edx, ebx
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x0c  ; mov eax, dword ptr [esi + 0xc]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x04  ; mov ecx, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x1e  ; mov ebx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x03 __asm _emit 0x46 __asm _emit 0x08  ; add eax, dword ptr [esi + 8]
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x0c  ; mov ecx, dword ptr [ebp + 0xc]
    __asm _emit 0x03 __asm _emit 0xc3  ; add eax, ebx
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_292c3e33b0  ; 68a0a11110
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_88d60e8259
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x40  ; add esp, 0x40
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}
