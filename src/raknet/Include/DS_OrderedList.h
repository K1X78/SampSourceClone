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
	// 0x00020bd0
	// 0x00020e00
	// 0x00020dd0
	int defaultOrderedListComparison(const key_type &a, const data_type &b)
	{
		if (a<b) return -1; if (a==b) return 0; return 1;
	}

	/// \note IMPORTANT! If you use defaultOrderedListComparison then call IMPLEMENT_DEFAULT_COMPARISON or you will get an unresolved external linker error.
	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)=defaultOrderedListComparison<key_type, data_type> >
	class RAK_DLL_EXPORT OrderedList
	{
	public:
		// 0x00021ad0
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

	// 0x0003b130
	// 0x00045d10
	// 0x00045de0
	// 0x000471d0
	// 0x00053da0
	// 0x00054980
	// 0x000206f0
	// 0x00020cd0
	// 0x00021c00
	// 0x00021c50
	// 0x00022aa0
	// 0x00022c40
	// 0x00026fb0
	// 0x000280a0
	// 0x00028780
	// 0x0002d460
	// 0x0002f390
	// 0x0002f3b0
	// 0x0002f590
	// 0x00046ee0
	// 0x0004ae00
	// 0x0004af50
	// 0x0004b090
	// 0x0004b1f0
	// 0x0004fc10
	// 0x00054e10
	OrderedList<key_type, data_type, comparison_function>::OrderedList()
	{
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x0003cc80

	// 0x00046ef0
	// 0x00047170

	// 0x00048000

	// 0x000540f0

	// 0x00054c80
	// 0x00050590
	// 0x0004b810
	// 0x0004b790
	// 0x0004b710
	// 0x0004b690
	// 0x0002fad0
	// 0x0002d800
	// 0x00029120
	// 0x00022fe0
	// 0x00022ac0
	// 0x000229b0
	// 0x00022770
	// 0x00022710
	// 0x000209c0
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
	// 0x000227c0
	// 0x0004b7e0
	// 0x0004b760
	// 0x0004b6e0
	// 0x00021b50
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

	// 0x0003b140
	// 0x00045df0



	// 0x00045fa0

	// 0x00053db0
	// 0x0002f5a0
	// 0x00044a20
	// 0x00054990
	// 0x0004eca0
	// 0x0004b200
	// 0x0004b0a0
	// 0x0004af60
	// 0x0004ae10
	// 0x0002d470
	// 0x00028860
	// 0x00021e00
	// 0x00021d40
	// 0x00021c60
	// 0x00020ce0
	// 0x00020700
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


	// 0x00045d20

	// 0x00045e80

	// 0x000471e0

	// 0x00054140
	// 0x0003ccd0
	// 0x0002fb20
	// 0x0002d850
	// 0x00054a30
	// 0x0004f690
	// 0x0004b2a0
	// 0x0004b140
	// 0x0004b000
	// 0x0004aeb0
	// 0x00029170
	// 0x00022ba0
	// 0x00022b10
	// 0x000227e0
	// 0x00021b70
	// 0x000207a0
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

	// 0x0003cd60
	// 0x0004b860
	// 0x0004b480
	// 0x00022840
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

	// 0x000471c0 thunk to 0x00046130
	// 0x00047240 thunk to 0x00046390
	// 0x0004b800 thunk to 0x0004b3d0
	// 0x0004b780 thunk to 0x0004b390
	// 0x0004b700 thunk to 0x0004b340
	// 0x0002d8d0 thunk to 0x0002d700
	// 0x00022c30 thunk to 0x00022410
	// 0x00022b90 thunk to 0x000221b0
	// 0x00022760 thunk to 0x00021c10
	void OrderedList<key_type, data_type, comparison_function>::RemoveAtIndex(const unsigned index)
	{
		orderedList.RemoveAtIndex(index);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

		// 0x00047250
		void OrderedList<key_type, data_type, comparison_function>::InsertAtIndex(const data_type &data, const unsigned index)
	{
		orderedList.Insert(data, index);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

		// 0x00047260
		void OrderedList<key_type, data_type, comparison_function>::InsertAtEnd(const data_type &data)
	{
		orderedList.Insert(data);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

		// 0x00046030
		void OrderedList<key_type, data_type, comparison_function>::Del(const unsigned num)
	{
		orderedList.Del(num);
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x00047270

	// 0x0003b1f0
	// 0x00045ef0
	// 0x00045f90
	// 0x00053e60
	// 0x00054ad0
	// 0x0004fea0
	// 0x0004b380
	// 0x0004b330
	// 0x0004b310
	// 0x0004b1d0
	// 0x0002f640
	// 0x0002d520
	// 0x000288f0
	// 0x00022ab0
	// 0x00021ec0
	// 0x00021d30
	// 0x00021cf0
	// 0x00021bf0
	// 0x00020840
	void OrderedList<key_type, data_type, comparison_function>::Clear(void)
	{
		orderedList.Clear();
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>

	// 0x0003b1e0
	// 0x00044210
	// 0x00045ee0
	// 0x00045d80


	// 0x00053e40
	// 0x00054ab0
	// 0x0002f630
	// 0x0002d510
	// 0x00028790
	// 0x00021ea0
	// 0x00021de0
	// 0x00020820
	data_type& OrderedList<key_type, data_type, comparison_function>::operator[]( const unsigned int position ) const
	{
		return orderedList[position];
	}

	template <class key_type, class data_type, int (*comparison_function)(const key_type&, const data_type&)>
	// 0x00044220
	// 0x00045d90
	// 0x00045f00

	// 0x00053e50
	// 0x00054ac0
	// 0x0002f650
	// 0x0002d530
	// 0x000287a0
	// 0x00021eb0
	// 0x00021df0
	// 0x00020830
	unsigned OrderedList<key_type, data_type, comparison_function>::Size(void) const
	{
		return orderedList.Size();
	}
}

#endif
