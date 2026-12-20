/// \file
/// \brief \b [Internal] Quicksort ordered list.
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

#include "DS_List.h"
#include "Export.h"

#ifndef __ORDERED_LIST_H
#define __ORDERED_LIST_H

/// The namespace DataStructures was only added to avoid compiler errors for commonly named data structures
/// As these data structures are stand-alone, you can use them outside of RakNet for your own projects if you wish.
namespace DataStructures
{
	template <class key_type, class data_type>
	// 0x00020690
	// 0x000208c0
	// 0x00020890
	int defaultOrderedListComparison(const key_type &a, const data_type &b)
	{
		if (a<b) return -1; if (a==b) return 0; return 1;
	}

	/// \note IMPORTANT! If you use defaultOrderedListComparison then call IMPLEMENT_DEFAULT_COMPARISON or you will get an unresolved external linker error.
	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)=defaultOrderedListComparison<key_type, data_type> >
	class RAK_DLL_EXPORT OrderedList
	{
	public:
		// 0x00021590
		static void IMPLEMENT_DEFAULT_COMPARISON(void) {DataStructures::defaultOrderedListComparison<key_type, data_type>(key_type(),data_type());}

		OrderedList();
		~OrderedList();
		OrderedList( const OrderedList& original_copy );
		OrderedList& operator= ( const OrderedList& original_copy );

		/// comparisonFunction must take a key_type and a data_type and return <0, ==0, or >0
		/// If the data type has comparison operators already defined then you can just use defaultComparison
		bool HasData(const key_type &key) const;
		unsigned GetIndexFromKey(const key_type &key, bool *objectExists) const;
		data_type GetElementFromKey(const key_type &key);
		unsigned Insert(const key_type &key, const data_type &data);
		unsigned Remove(const key_type &key);
		data_type& operator[] ( const unsigned int position ) const;
		void RemoveAtIndex(const unsigned index);
		void InsertAtIndex(const data_type &data, const unsigned index);
		void InsertAtEnd(const data_type &data);
		void Del(const unsigned num=1);
		void Clear(void);		
		unsigned Size(void) const;

	protected:
		DataStructures::List<data_type> orderedList;
	};

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x0003abf0
	// 0x000457d0
	// 0x000458a0
	// 0x00046c90
	// 0x00053860
	// 0x00054440
	// 0x000201b0
	// 0x00020790
	// 0x000216c0
	// 0x00021710
	// 0x00022560
	// 0x00022700
	// 0x00026a70
	// 0x00027b60
	// 0x00028240
	// 0x0002cf20
	// 0x0002ee50
	// 0x0002ee70
	// 0x0002f050
	// 0x000469a0
	// 0x0004a8c0
	// 0x0004aa10
	// 0x0004ab50
	// 0x0004acb0
	// 0x0004f6d0
	// 0x000548d0
	OrderedList<key_type, data_type, comparison_function>::OrderedList()
	{
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x0003c740

	// 0x000469b0
	// 0x00046c30

	// 0x00047ac0

	// 0x00053bb0

	// 0x00054740
	// 0x00050050
	// 0x0004b2d0
	// 0x0004b250
	// 0x0004b1d0
	// 0x0004b150
	// 0x0002f590
	// 0x0002d2c0
	// 0x00028be0
	// 0x00022aa0
	// 0x00022580
	// 0x00022470
	// 0x00022230
	// 0x000221d0
	// 0x00020480
	OrderedList<key_type, data_type, comparison_function>::~OrderedList()
	{
		Clear();
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	OrderedList<key_type, data_type, comparison_function>::OrderedList( const OrderedList& original_copy )
	{
		orderedList=original_copy.orderedList;
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	OrderedList<key_type, data_type, comparison_function>& OrderedList<key_type, data_type, comparison_function>::operator= ( const OrderedList& original_copy )
	{
		orderedList=original_copy.orderedList;
		return *this;
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>
	// 0x00022280
	// 0x0004b2a0
	// 0x0004b220
	// 0x0004b1a0
	// 0x00021610
	bool OrderedList<key_type, data_type, comparison_function>::HasData(const key_type &key) const
	{
		bool objectExists;
		unsigned index;
		index = GetIndexFromKey(key, &objectExists);
		return objectExists;
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	data_type OrderedList<key_type, data_type, comparison_function>::GetElementFromKey(const key_type &key)
	{
		bool objectExists;
		unsigned index;
		index = GetIndexFromKey(key, &objectExists);
		assert(objectExists);
		return orderedList[index];
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x0003ac00
	// 0x000458b0



	// 0x00045a60

	// 0x00053870
	// 0x0002f060
	// 0x000444e0
	// 0x00054450
	// 0x0004e760
	// 0x0004acc0
	// 0x0004ab60
	// 0x0004aa20
	// 0x0004a8d0
	// 0x0002cf30
	// 0x00028320
	// 0x000218c0
	// 0x00021800
	// 0x00021720
	// 0x000207a0
	// 0x000201c0
	unsigned OrderedList<key_type, data_type, comparison_function>::GetIndexFromKey(const key_type &key, bool *objectExists) const
	{
		int index, upperBound, lowerBound;
		int res;

		if (orderedList.Size()==0)
		{
			*objectExists=false;
			return 0;
		}

		upperBound=(int)orderedList.Size()-1;
		lowerBound=0;
		index = (int)orderedList.Size()/2;

#ifdef _MSC_VER
	#pragma warning( disable : 4127 ) // warning C4127: conditional expression is constant
#endif
		while (1)
		{
			res = comparison_function(key,orderedList[index]);
			if (res==0)
			{
				*objectExists=true;
				return index;
			}
			else if (res<0)
			{
				upperBound=index-1;
			}
			else// if (res>0)
			{
				lowerBound=index+1;
			}

			index=lowerBound+(upperBound-lowerBound)/2;

			if (lowerBound>upperBound)
			{
				*objectExists=false;
				return lowerBound; // No match
			}
		}
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>


	// 0x000457e0

	// 0x00045940

	// 0x00046ca0

	// 0x00053c00
	// 0x0003c790
	// 0x0002f5e0
	// 0x0002d310
	// 0x000544f0
	// 0x0004f150
	// 0x0004ad60
	// 0x0004ac00
	// 0x0004aac0
	// 0x0004a970
	// 0x00028c30
	// 0x00022660
	// 0x000225d0
	// 0x000222a0
	// 0x00021630
	// 0x00020260
	unsigned OrderedList<key_type, data_type, comparison_function>::Insert(const key_type &key, const data_type &data)
	{
		bool objectExists;
		unsigned index;
		index = GetIndexFromKey(key, &objectExists);

		// Don't allow duplicate insertion.
		if (objectExists)
			return (unsigned)-1;

		if (index>=orderedList.Size())
		{
			orderedList.Insert(data);
			return orderedList.Size()-1;
		}
		else
		{
			orderedList.Insert(data,index);
			return index;
		}		
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x0003c820
	// 0x0004b320
	// 0x0004af40
	// 0x00022300
	unsigned OrderedList<key_type, data_type, comparison_function>::Remove(const key_type &key)
	{
		bool objectExists;
		unsigned index;
		index = GetIndexFromKey(key, &objectExists);

		// Can't find the element to remove if this assert hits
		assert(objectExists==true);
		if (objectExists==false)
			return 0;

		orderedList.RemoveAtIndex(index);
		return index;
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x00046c80 thunk to 0x00045bf0
	// 0x00046d00 thunk to 0x00045e50
	// 0x0004b2c0 thunk to 0x0004ae90
	// 0x0004b240 thunk to 0x0004ae50
	// 0x0004b1c0 thunk to 0x0004ae00
	// 0x0002d390 thunk to 0x0002d1c0
	// 0x000226f0 thunk to 0x00021ed0
	// 0x00022650 thunk to 0x00021c70
	// 0x00022220 thunk to 0x000216d0
	void OrderedList<key_type, data_type, comparison_function>::RemoveAtIndex(const unsigned index)
	{
		orderedList.RemoveAtIndex(index);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

		// 0x00046d10
		void OrderedList<key_type, data_type, comparison_function>::InsertAtIndex(const data_type &data, const unsigned index)
	{
		orderedList.Insert(data, index);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

		// 0x00046d20
		void OrderedList<key_type, data_type, comparison_function>::InsertAtEnd(const data_type &data)
	{
		orderedList.Insert(data);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

		// 0x00045af0
		void OrderedList<key_type, data_type, comparison_function>::Del(const unsigned num)
	{
		orderedList.Del(num);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x00046d30

	// 0x0003acb0
	// 0x000459b0
	// 0x00045a50
	// 0x00053920
	// 0x00054590
	// 0x0004f960
	// 0x0004ae40
	// 0x0004adf0
	// 0x0004add0
	// 0x0004ac90
	// 0x0002f100
	// 0x0002cfe0
	// 0x000283b0
	// 0x00022570
	// 0x00021980
	// 0x000217f0
	// 0x000217b0
	// 0x000216b0
	// 0x00020300
	void OrderedList<key_type, data_type, comparison_function>::Clear(void)
	{
		orderedList.Clear();
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x0003aca0
	// 0x00043cd0
	// 0x000459a0
	// 0x00045840


	// 0x00053900
	// 0x00054570
	// 0x0002f0f0
	// 0x0002cfd0
	// 0x00028250
	// 0x00021960
	// 0x000218a0
	// 0x000202e0
	data_type& OrderedList<key_type, data_type, comparison_function>::operator[]( const unsigned int position ) const
	{
		return orderedList[position];
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>
	// 0x00043ce0
	// 0x00045850
	// 0x000459c0

	// 0x00053910
	// 0x00054580
	// 0x0002f110
	// 0x0002cff0
	// 0x00028260
	// 0x00021970
	// 0x000218b0
	// 0x000202f0
	unsigned OrderedList<key_type, data_type, comparison_function>::Size(void) const
	{
		return orderedList.Size();
	}
}

#endif
