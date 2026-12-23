/// \file
/// \brief A structure that holds all statistical data returned by RakNet.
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


#ifndef __RAK_NET_STATISTICS_H
#define __RAK_NET_STATISTICS_H

#include "PacketPriority.h"
#include "Export.h"
#include "NetworkTypes.h"

/// \brief Network Statisics Usage 
///
/// Store Statistics information related to network usage 
// for samp compatibility: samp.dll was built with the structure packed
// (totalBitsSent at +0xb8, bitsReceived at +0xd8: 0x100607f0), the server
// with natural alignment (+0xc0 and +0xe0, 0x138 bytes in the RPC 102 reply
// 0x497890 copies).  The client's RakNet build defines the macro below.
#if defined(SAMP_RAKNET_PACKED_STATISTICS)
#pragma pack(push, 1)
#endif
struct RAK_DLL_EXPORT RakNetStatisticsStruct
{
	unsigned messageSendBuffer[ NUMBER_OF_PRIORITIES ];
	unsigned messagesSent[ NUMBER_OF_PRIORITIES ];

	// for samp compatibility: reliable messages sent per priority.  SA-MP's
	// GenerateDatagram (0x0045e610) counts them; operator+= does not sum them.
	unsigned reliableMessagesSent[ NUMBER_OF_PRIORITIES ];

	unsigned long long messageDataBitsSent[ NUMBER_OF_PRIORITIES ];
	unsigned long long messageTotalBitsSent[ NUMBER_OF_PRIORITIES ];

	unsigned packetsContainingOnlyAcknowlegements;
	unsigned acknowlegementsSent;
	unsigned acknowlegementsPending;
	unsigned long long acknowlegementBitsSent;
	unsigned packetsContainingOnlyAcknowlegementsAndResends;
	unsigned messageResends;
	unsigned long long messageDataBitsResent;
	unsigned long long messagesTotalBitsResent;
	unsigned messagesOnResendQueue;
	unsigned numberOfUnsplitMessages;
	unsigned numberOfSplitMessages;
	unsigned totalSplits;
	unsigned packetsSent;
	unsigned long long encryptionBitsSent;
	unsigned long long totalBitsSent;
	unsigned sequencedMessagesOutOfOrder;
	unsigned sequencedMessagesInOrder;
	unsigned orderedMessagesOutOfOrder;
	unsigned orderedMessagesInOrder;
	unsigned packetsReceived;
	unsigned packetsWithBadCRCReceived;
	unsigned long long bitsReceived;
	unsigned long long bitsWithBadCRCReceived;
	unsigned acknowlegementsReceived;
	unsigned duplicateAcknowlegementsReceived;
	unsigned messagesReceived;
	unsigned invalidMessagesReceived;
	unsigned duplicateMessagesReceived;
	unsigned messagesWaitingForReassembly;
	unsigned internalOutputQueueSize;
	double bitsPerSecond;
	RakNetTime connectionStartTime;

	// for samp compatibility: private statistics state
	RakNetTime field_110;
	unsigned field_114;
	unsigned field_118;
	RakNetTime field_11C;
	unsigned field_120;
	unsigned field_124;


	// 0x00038060
#ifdef SAMP_RAKNET_CLIENT
	// samp.dll's operator returns nothing (ret 4, no copy out)
	void operator +=(const RakNetStatisticsStruct& other)
#else
	RakNetStatisticsStruct operator +=(const RakNetStatisticsStruct& other)
#endif
	{
		unsigned i;
		for (i=0; i < NUMBER_OF_PRIORITIES; i++)
		{
			messageSendBuffer[i]+=other.messageSendBuffer[i];
			messagesSent[i]+=other.messagesSent[i];
			messageDataBitsSent[i]+=other.messageDataBitsSent[i];
			messageTotalBitsSent[i]+=other.messageTotalBitsSent[i];
		}

		packetsContainingOnlyAcknowlegements+=other.packetsContainingOnlyAcknowlegements;
#ifdef SAMP_RAKNET_CLIENT
		// samp.dll adds the acknowledgement-only packet count here
		acknowlegementsSent+=other.packetsContainingOnlyAcknowlegements;
#else
		acknowlegementsSent+=other.acknowlegementsSent;
#endif
		acknowlegementsPending+=other.acknowlegementsPending;
		acknowlegementBitsSent+=other.acknowlegementBitsSent;
		packetsContainingOnlyAcknowlegementsAndResends+=other.packetsContainingOnlyAcknowlegementsAndResends;
		messageResends+=other.messageResends;
		messageDataBitsResent+=other.messageDataBitsResent;
		messagesTotalBitsResent+=other.messagesTotalBitsResent;
		messagesOnResendQueue+=other.messagesOnResendQueue;
		numberOfUnsplitMessages+=other.numberOfUnsplitMessages;
		numberOfSplitMessages+=other.numberOfSplitMessages;
		totalSplits+=other.totalSplits;
		packetsSent+=other.packetsSent;
		encryptionBitsSent+=other.encryptionBitsSent;
		totalBitsSent+=other.totalBitsSent;
		sequencedMessagesOutOfOrder+=other.sequencedMessagesOutOfOrder;
		sequencedMessagesInOrder+=other.sequencedMessagesInOrder;
		orderedMessagesOutOfOrder+=other.orderedMessagesOutOfOrder;
		orderedMessagesInOrder+=other.orderedMessagesInOrder;
		packetsReceived+=other.packetsReceived;
		packetsWithBadCRCReceived+=other.packetsWithBadCRCReceived;
		bitsReceived+=other.bitsReceived;
		bitsWithBadCRCReceived+=other.bitsWithBadCRCReceived;
		acknowlegementsReceived+=other.acknowlegementsReceived;
		duplicateAcknowlegementsReceived+=other.duplicateAcknowlegementsReceived;
		messagesReceived+=other.messagesReceived;
		invalidMessagesReceived+=other.invalidMessagesReceived;
		duplicateMessagesReceived+=other.duplicateMessagesReceived;
		messagesWaitingForReassembly+=other.messagesWaitingForReassembly;
		internalOutputQueueSize+=other.internalOutputQueueSize;

#ifndef SAMP_RAKNET_CLIENT
		return *this;
#endif
	}
};
#if defined(SAMP_RAKNET_PACKED_STATISTICS)
#pragma pack(pop)
#endif

/// Verbosity supports 0 (low), 1 (medium), 2 (high), 4 (SA-MP client detail)
/// \param[in] s The Statistical information to format out
/// \param[in] buffer The buffer containing a formated report
/// \param[in] verbosityLevel 
/// 0 low
/// 1 medium 
/// 2 high 
/// 4 SA-MP client detail (0.3.DL-R1 native mode)
void StatisticsToString( RakNetStatisticsStruct *s, char *buffer, int verbosityLevel );

#endif
