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

		// 0x00043cf0
		// 0x00044100
		// 0x000446d0
		// 0x00044ca0
		// 0x000537a0
		// 0x00054290
		// 0x00038a40
		// 0x00038b40
		// 0x00039510
		// 0x000443a0

		// 0x000264c0
		// 0x00044210
		// 0x00020000
		// 0x000206c0
		// 0x00020a00
		// 0x00020f60
		// 0x000210c0
		// 0x000211f0
		// 0x000245a0
		// 0x00026fa0
		// 0x000270c0
		// 0x00027170
		// 0x000273c0
		// 0x000277d0
		// 0x0002ac90
		// 0x0002c810
		// 0x0002ef50
		// 0x00030cc0
		// 0x00031470
		// 0x00044980
		// 0x0004a140
		// 0x0004a2b0
		// 0x0004a420
		// 0x0004a5d0
		// 0x0004e6c0
		// 0x0004ed30
		// 0x000552d0
		// 0x00056b70
		List<list_type>::List()
	{
		allocation_size = 0;
		listArray = 0;
		list_size = 0;
	}

	template <class list_type>

		// 0x000443b0

		// 0x00045c30
		// 0x00020d10
		// 0x00020f70
		// 0x00021990
		// 0x00021a20
		// 0x00028070
		// 0x0004f2a0
		// 0x00056b80
		// 0x000552e0
		// 0x000542a0
		// 0x000537b0
		// 0x0004e6d0
		// 0x0004a5e0
		// 0x0004a430
		// 0x0004a2c0
		// 0x0004a150
		// 0x00044cb0
		// 0x000446e0
		// 0x00044110
		// 0x00043d00
		// 0x00039520
		// 0x00038b50
		// 0x00038a50
		// 0x00031480
		// 0x00030cd0
		// 0x0002ef60
		// 0x0002c820
		// 0x0002aca0
		// 0x000277e0
		// 0x000273d0
		// 0x00027180
		// 0x00026fb0
		// 0x000245b0
		// 0x00020a10
		// 0x000206d0
		// 0x00020010
		List<list_type>::~List()
	{
		if (allocation_size>0)
			delete [] listArray;
	}


	template <class list_type>
		// 0x00027110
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
		// 0x0004adc0
		// 0x0004ac80
		// 0x0004ab40
		// 0x0004a9f0
		// 0x00020840
		inline list_type& List<list_type>::operator[] ( const unsigned int position ) const
	{
#ifdef _DEBUG
		assert ( position < list_size );
#endif
		return listArray[ position ];
	}

	template <class list_type>



		// 0x00045d50

		// 0x00053a00
		// 0x00027470
		// 0x0002f1f0
		// 0x0003ad90
		// 0x00044440
		// 0x00044780
		// 0x0004a680
		// 0x0004a4e0
		// 0x0004a370
		// 0x0002d0d0
		// 0x00020920
		// 0x000200c0
		// 0x00054350
		// 0x0004ebd0
		// 0x0004a200
		// 0x00021db0
		// 0x00021b50
		// 0x00020aa0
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


		// 0x000443d0
		// 0x00044710

		// 0x00045c60

		// 0x00053930
		// 0x000245e0
		// 0x00026fe0
		// 0x000271b0
		// 0x00027400
		// 0x00027810
		// 0x0002f120
		// 0x00030d00
		// 0x000314b0
		// 0x00038a80
		// 0x00038b80
		// 0x0003ad00
		// 0x00044140
		// 0x00044ce0
		// 0x0004a610
		// 0x0004e6f0
		// 0x00055310
		// 0x00056bb0
		// 0x000542d0
		// 0x0004a460
		// 0x0004a2f0
		// 0x0004a180
		// 0x0002d000
		// 0x0002acc0
		// 0x00020a30
		// 0x00020040
		// 0x0004f2d0
		// 0x0004eec0
		// 0x000280a0
		// 0x00021cb0
		// 0x00021a50
		// 0x00020700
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

		// 0x00043d30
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

		// 0x0003ae40
		// 0x000281a0

		// 0x0003acc0
		// 0x00045bf0
		// 0x00045e50
		// 0x000216d0
		// 0x0002d1c0
		// 0x00031be0
		// 0x0004aed0
		// 0x00055d80
		// 0x0004ae90
		// 0x0004ae50
		// 0x0004ae00
		// 0x0002b4d0
		// 0x00021ed0
		// 0x00021c70
		// 0x000217c0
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

		// 0x00038c00
		// 0x0004e4a0
		unsigned int List<list_type>::GetIndexOf( const list_type input )
	{
		for ( unsigned int i = 0; i < list_size; ++i )
			if ( listArray[ i ] == input )
				return i;

		return MAX_UNSIGNED_LONG;
	}

	template <class list_type>
		// 0x0004e800
		// 0x0004ade0
		// 0x0004aca0
		// 0x0004aa00
		// 0x00020850
		inline unsigned int List<list_type>::Size( void ) const
	{
		return list_size;
	}

	template <class list_type>

		// 0x00045e90

		// 0x00038b00
		// 0x00043de0
		// 0x000441d0
		// 0x00044820
		// 0x00044940
		// 0x00053800
		// 0x00054400
		// 0x00020170
		// 0x000209c0
		// 0x00020fc0
		// 0x00021060
		// 0x00021210
		// 0x000219c0
		// 0x000278a0
		// 0x000281e0
		// 0x0002ad60
		// 0x0002c860
		// 0x0002ee90
		// 0x0002efa0
		// 0x00031530
		// 0x00039560
		// 0x0004a590
		// 0x0004a720
		// 0x0004a770
		// 0x0004a7c0
		// 0x0004f3f0
		// 0x00055390
		// 0x00056c40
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
