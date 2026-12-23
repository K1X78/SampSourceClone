/// \file
/// \brief \b [Internal] Array based list.  Usually the Queue class is used instead, since it has all the same functionality and is only worse at random access.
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

#ifndef __LIST_H
#define __LIST_H 

#include <assert.h>
#include <string.h> // memmove
#include "Export.h"

/// Maximum unsigned long
static const unsigned int MAX_UNSIGNED_LONG = 4294967295U;

/// The namespace DataStructures was only added to avoid compiler errors for commonly named data structures
/// As these data structures are stand-alone, you can use them outside of RakNet for your own projects if you wish.
namespace DataStructures
{
	/// \brief Array based implementation of a list.
	template <class list_type>
	class RAK_DLL_EXPORT List
	{	
	public:
		/// Default constructor
		List();

		/// Destructor
		~List();
		
		/// Copy constructor
		/// \param[in]  original_copy The list to duplicate 
		List( const List& original_copy );
		
		/// Assign one list to another
		List& operator= ( const List& original_copy );
		
		/// Access an element by its index in the array 
		/// \param[in]  position The index into the array. 
		/// \return The element at position \a position. 
		list_type& operator[] ( const unsigned int position ) const;
		
		/// Insert an element at position \a position in the list 
		/// \param[in] input The new element. 
		/// \param[in] position The position of the new element. 		
		void Insert( const list_type input, const unsigned int position );
		
		/// Insert at the end of the list.
		/// \param[in] input The new element. 
		void Insert( const list_type input );
		
		/// Replace the value at \a position by \a input.  If the size of
		/// the list is less than @em position, it increase the capacity of
		/// the list and fill slot with @em filler.
		/// \param[in] input The element to replace at position @em position. 
		/// \param[in] filler The element use to fill new allocated capacity. 
		/// \param[in] position The position of input in the list. 		
		void Replace( const list_type input, const list_type filler, const unsigned int position );
		
		/// Replace the last element of the list by \a input .
		/// \param[in] input The element used to replace the last element. 
		void Replace( const list_type input );
		
		/// Delete the element at position \a position. 
		/// \param[in] position The index of the element to delete 
		void RemoveAtIndex( const unsigned int position );
		
		/// Delete the element at the end of the list 
		void Del(const unsigned num=1);
		
		/// Returns the index of the specified item or MAX_UNSIGNED_LONG if not found
		/// \param[in] input The element to check for 
		/// \return The index or position of @em input in the list. 
		/// \retval MAX_UNSIGNED_LONG The object is not in the list
		/// \retval [Integer] The index of the element in the list
		unsigned int GetIndexOf( const list_type input );
		
		/// \return The number of elements in the list
		unsigned int Size( void ) const;
		
		/// Clear the list		
		void Clear( bool doNotDeallocate=false );
		
		/// Frees overallocated members, to use the minimum memory necessary
		/// \attention 
		/// This is a slow operation		
		void Compress( void );
		
	private:
		/// An array of user values
		list_type* listArray;
		
		/// Number of elements in the list 		
		unsigned int list_size;
		
		/// Size of \a array 		
		unsigned int allocation_size;
	};
	template <class list_type>

		// 0x00044230
		// 0x00044640
		// 0x00044c10
		// 0x000451e0
		// 0x00053ce0
		// 0x000547d0
		// 0x00038f80
		// 0x00039080
		// 0x00039a50
		// 0x000448e0

		// 0x00026a00
		// 0x00044750
		// 0x00020540
		// 0x00020c00
		// 0x00020f40
		// 0x000214a0
		// 0x00021600
		// 0x00021730
		// 0x00024ae0
		// 0x000274e0
		// 0x00027600
		// 0x000276b0
		// 0x00027900
		// 0x00027d10
		// 0x0002b1d0
		// 0x0002cd50
		// 0x0002f490
		// 0x00031200
		// 0x000319b0
		// 0x00044ec0
		// 0x0004a680
		// 0x0004a7f0
		// 0x0004a960
		// 0x0004ab10
		// 0x0004ec00
		// 0x0004f270
		// 0x00055810
		// 0x000570b0
		List<list_type>::List()
	{
		allocation_size = 0;
		listArray = 0;
		list_size = 0;
	}

	template <class list_type>

		// 0x000448f0

		// 0x00046170
		// 0x00021250
		// 0x000214b0
		// 0x00021ed0
		// 0x00021f60
		// 0x000285b0
		// 0x0004f7e0
		// 0x000570c0
		// 0x00055820
		// 0x000547e0
		// 0x00053cf0
		// 0x0004ec10
		// 0x0004ab20
		// 0x0004a970
		// 0x0004a800
		// 0x0004a690
		// 0x000451f0
		// 0x00044c20
		// 0x00044650
		// 0x00044240
		// 0x00039a60
		// 0x00039090
		// 0x00038f90
		// 0x000319c0
		// 0x00031210
		// 0x0002f4a0
		// 0x0002cd60
		// 0x0002b1e0
		// 0x00027d20
		// 0x00027910
		// 0x000276c0
		// 0x000274f0
		// 0x00024af0
		// 0x00020f50
		// 0x00020c10
		// 0x00020550
		List<list_type>::~List()
	{
		if (allocation_size>0)
			delete [] listArray;
	}


	template <class list_type>
		// 0x00027650
		List<list_type>::List( const List& original_copy )
	{
		// Allocate memory for copy

		if ( original_copy.list_size == 0 )
		{
			list_size = 0;
			allocation_size = 0;
		}
		else
		{
			listArray = new list_type [ original_copy.list_size ];

			//for ( unsigned int counter = 0; counter < original_copy.list_size; ++counter )
			//	listArray[ counter ] = original_copy.listArray[ counter ];

			// Don't call constructors, assignment operators, etc.
			memcpy(listArray, original_copy.listArray, original_copy.list_size*sizeof(list_type));

			list_size = allocation_size = original_copy.list_size;
		}
	}

	template <class list_type>

		List<list_type>& List<list_type>::operator= ( const List& original_copy )
	{
		if ( ( &original_copy ) != this )
		{
			Clear();

			// Allocate memory for copy

			if ( original_copy.list_size == 0 )
			{
				list_size = 0;
				allocation_size = 0;
			}

			else
			{
				listArray = new list_type [ original_copy.list_size ];

				//for ( unsigned int counter = 0; counter < original_copy.list_size; ++counter )
				//	listArray[ counter ] = original_copy.listArray[ counter ];
				// Don't call constructors, assignment operators, etc.
				memcpy(listArray, original_copy.listArray, original_copy.list_size*sizeof(list_type));

				list_size = allocation_size = original_copy.list_size;
			}
		}

		return *this;
	}


	template <class list_type>
		// 0x0004b300
		// 0x0004b1c0
		// 0x0004b080
		// 0x0004af30
		// 0x00020d80
		inline list_type& List<list_type>::operator[] ( const unsigned int position ) const
	{
#ifdef _DEBUG
		assert ( position < list_size );
#endif
		return listArray[ position ];
	}

	template <class list_type>



		// 0x00046290

		// 0x00053f40
		// 0x000279b0
		// 0x0002f730
		// 0x0003b2d0
		// 0x00044980
		// 0x00044cc0
		// 0x0004abc0
		// 0x0004aa20
		// 0x0004a8b0
		// 0x0002d610
		// 0x00020e60
		// 0x00020600
		// 0x00054890
		// 0x0004f110
		// 0x0004a740
		// 0x000222f0
		// 0x00022090
		// 0x00020fe0
		void List<list_type>::Insert( const list_type input, const unsigned int position )
	{
#ifdef _DEBUG
		assert( position <= list_size );
#endif

		// Reallocate list if necessary
		if ( list_size == allocation_size )
		{
			// allocate twice the currently allocated memory
			list_type * new_array;

			if ( allocation_size == 0 )
				allocation_size = 16;
			else
				allocation_size *= 2;

			new_array = new list_type [ allocation_size ];

			// copy old array over
			//for ( unsigned int counter = 0; counter < list_size; ++counter )
			//	new_array[ counter ] = listArray[ counter ];

			// Don't call constructors, assignment operators, etc.
			memcpy(new_array, listArray, list_size*sizeof(list_type));

			// set old array to point to the newly allocated and twice as large array
			delete[] listArray;

			listArray = new_array;
		}

		// Move the elements in the list to make room
		//for ( unsigned int counter = list_size; counter != position; counter-- )
		//	listArray[ counter ] = listArray[ counter - 1 ];

		// Don't call constructors, assignment operators, etc.
		memmove(listArray+position+1, listArray+position, (list_size-position)*sizeof(list_type));

		// Insert the new item at the correct spot
		listArray[ position ] = input;

		++list_size;

	}


	template <class list_type>


		// 0x00044910
		// 0x00044c50

		// 0x000461a0

		// 0x00053e70
		// 0x00024b20
		// 0x00027520
		// 0x000276f0
		// 0x00027940
		// 0x00027d50
		// 0x0002f660
		// 0x00031240
		// 0x000319f0
		// 0x00038fc0
		// 0x000390c0
		// 0x0003b240
		// 0x00044680
		// 0x00045220
		// 0x0004ab50
		// 0x0004ec30
		// 0x00055850
		// 0x000570f0
		// 0x00054810
		// 0x0004a9a0
		// 0x0004a830
		// 0x0004a6c0
		// 0x0002d540
		// 0x0002b200
		// 0x00020f70
		// 0x00020580
		// 0x0004f810
		// 0x0004f400
		// 0x000285e0
		// 0x000221f0
		// 0x00021f90
		// 0x00020c40
		void List<list_type>::Insert( const list_type input )
	{
		// Reallocate list if necessary

		if ( list_size == allocation_size )
		{
			// allocate twice the currently allocated memory
			list_type * new_array;

			if ( allocation_size == 0 )
				allocation_size = 16;
			else
				allocation_size *= 2;

			new_array = new list_type [ allocation_size ];

			// copy old array over
			//	for ( unsigned int counter = 0; counter < list_size; ++counter )
			//		new_array[ counter ] = listArray[ counter ];

			// Don't call constructors, assignment operators, etc.
			memcpy(new_array, listArray, list_size*sizeof(list_type));

			// set old array to point to the newly allocated and twice as large array
			delete[] listArray;

			listArray = new_array;
		}

		// Insert the new item at the correct spot
		listArray[ list_size ] = input;

		++list_size;
	}

	template <class list_type>

		// 0x00044270
		inline void List<list_type>::Replace( const list_type input, const list_type filler, const unsigned int position )
	{
		if ( ( list_size > 0 ) && ( position < list_size ) )
		{
			// Direct replacement
			listArray[ position ] = input;
		}
		else
		{
			if ( position >= allocation_size )
			{
				// Reallocate the list to size position and fill in blanks with filler
				list_type * new_array;
				allocation_size = position + 1;

				new_array = new list_type [ allocation_size ];

				// copy old array over

				//for ( unsigned int counter = 0; counter < list_size; ++counter )
				//	new_array[ counter ] = listArray[ counter ];

				// Don't call constructors, assignment operators, etc.
				memcpy(new_array, listArray, list_size*sizeof(list_type));

				// set old array to point to the newly allocated array
				delete[] listArray;

				listArray = new_array;
			}

			// Fill in holes with filler
			while ( list_size < position )
				listArray[ list_size++ ] = filler;

			// Fill in the last element with the new item
			listArray[ list_size++ ] = input;

#ifdef _DEBUG

			assert( list_size == position + 1 );

#endif

		}
	}

	template <class list_type>

		inline void List<list_type>::Replace( const list_type input )
	{
		if ( list_size > 0 )
			listArray[ list_size - 1 ] = input;
	}

	template <class list_type>

		// 0x0003b380
		// 0x000286e0

		// 0x0003b200
		// 0x00046130
		// 0x00046390
		// 0x00021c10
		// 0x0002d700
		// 0x00032120
		// 0x0004b410
		// 0x000562c0
		// 0x0004b3d0
		// 0x0004b390
		// 0x0004b340
		// 0x0002ba10
		// 0x00022410
		// 0x000221b0
		// 0x00021d00
		void List<list_type>::RemoveAtIndex( const unsigned int position )
	{
#ifdef _DEBUG
		assert( position < list_size );
#endif

		if ( position < list_size )
		{
			// Compress the array
			/*
			for ( unsigned int counter = position; counter < list_size - 1 ; ++counter )
			listArray[ counter ] = listArray[ counter + 1 ];
			*/
			memmove(listArray+position, listArray+position+1, (list_size-1-position) * sizeof(list_type));

			Del();
		}
	}

	template <class list_type>

		inline void List<list_type>::Del( const unsigned num )
	{
		// Delete the last elements on the list.  No compression needed
#ifdef _DEBUG
		assert(list_size>=num);
#endif
		list_size-=num;
	}

	template <class list_type>

		// 0x00039140
		// 0x0004e9e0
		unsigned int List<list_type>::GetIndexOf( const list_type input )
	{
		for ( unsigned int i = 0; i < list_size; ++i )
			if ( listArray[ i ] == input )
				return i;

		return MAX_UNSIGNED_LONG;
	}

	template <class list_type>
		// 0x0004ed40
		// 0x0004b320
		// 0x0004b1e0
		// 0x0004af40
		// 0x00020d90
		inline unsigned int List<list_type>::Size( void ) const
	{
		return list_size;
	}

	template <class list_type>

		// 0x000463d0

		// 0x00039040
		// 0x00044320
		// 0x00044710
		// 0x00044d60
		// 0x00044e80
		// 0x00053d40
		// 0x00054940
		// 0x000206b0
		// 0x00020f00
		// 0x00021500
		// 0x000215a0
		// 0x00021750
		// 0x00021f00
		// 0x00027de0
		// 0x00028720
		// 0x0002b2a0
		// 0x0002cda0
		// 0x0002f3d0
		// 0x0002f4e0
		// 0x00031a70
		// 0x00039aa0
		// 0x0004aad0
		// 0x0004ac60
		// 0x0004acb0
		// 0x0004ad00
		// 0x0004f930
		// 0x000558d0
		// 0x00057180
		void List<list_type>::Clear( bool doNotDeallocate )
	{
		if ( allocation_size == 0 )
			return;

		if (allocation_size>512 && doNotDeallocate==false)
		{
			delete [] listArray;
			allocation_size = 0;
			listArray = 0;
		}
		list_size = 0;
	}

	template <class list_type>

		void List<list_type>::Compress( void )
	{
		list_type * new_array;

		if ( allocation_size == 0 )
			return ;

		new_array = new list_type [ allocation_size ];

		// copy old array over
		//for ( unsigned int counter = 0; counter < list_size; ++counter )
		//	new_array[ counter ] = listArray[ counter ];

		// Don't call constructors, assignment operators, etc.
		memcpy(new_array, listArray, list_size*sizeof(list_type));

		// set old array to point to the newly allocated array
		delete[] listArray;

		listArray = new_array;
	}
	
} // End namespace

#endif
