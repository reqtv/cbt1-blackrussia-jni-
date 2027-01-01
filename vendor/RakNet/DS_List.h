// by reqtv & larevisegod
#ifndef __LIST_H
#define __LIST_H 

#include <assert.h>
#include <string.h> 
#include "Export.h"


static const unsigned int MAX_UNSIGNED_LONG = 4294967295U;



namespace DataStructures
{
	
	template <class list_type>
	class RAK_DLL_EXPORT List
	{	
	public:
		
		List();

		
		~List();
		
		
		
		List( const List& original_copy );
		
		
		List& operator= ( const List& original_copy );
		
		
		
		
		list_type& operator[] ( const unsigned int position ) const;
		
		
		
		
		void Insert( const list_type input, const unsigned int position );
		
		
		
		void Insert( const list_type input );
		
		
		
		
		
		
		
		void Replace( const list_type input, const list_type filler, const unsigned int position );
		
		
		
		void Replace( const list_type input );
		
		
		
		void RemoveAtIndex( const unsigned int position );
		
		
		void Del(const unsigned num=1);
		
		
		
		
		
		
		unsigned int GetIndexOf( const list_type input );
		
		
		unsigned int Size( void ) const;
		
		
		void Clear( bool doNotDeallocate=false );
		
		
		
		
		void Compress( void );
		
	private:
		
		list_type* listArray;
		
		
		unsigned int list_size;
		
		
		unsigned int allocation_size;
	};
	template <class list_type>
		List<list_type>::List()
	{
		allocation_size = 0;
		listArray = 0;
		list_size = 0;
	}

	template <class list_type>
		List<list_type>::~List()
	{
		if (allocation_size>0)
			delete [] listArray;
	}


	template <class list_type>
		List<list_type>::List( const List& original_copy )
	{
		

		if ( original_copy.list_size == 0 )
		{
			list_size = 0;
			allocation_size = 0;
		}
		else
		{
			listArray = new list_type [ original_copy.list_size ];

			
			

			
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

			

			if ( original_copy.list_size == 0 )
			{
				list_size = 0;
				allocation_size = 0;
			}

			else
			{
				listArray = new list_type [ original_copy.list_size ];

				
				
				
				memcpy(listArray, original_copy.listArray, original_copy.list_size*sizeof(list_type));

				list_size = allocation_size = original_copy.list_size;
			}
		}

		return *this;
	}


	template <class list_type>
		inline list_type& List<list_type>::operator[] ( const unsigned int position ) const
	{
#ifdef _DEBUG
		assert ( position < list_size );
#endif
		return listArray[ position ];
	}

	template <class list_type>
		void List<list_type>::Insert( const list_type input, const unsigned int position )
	{
#ifdef _DEBUG
		assert( position <= list_size );
#endif

		
		if ( list_size == allocation_size )
		{
			
			list_type * new_array;

			if ( allocation_size == 0 )
				allocation_size = 16;
			else
				allocation_size *= 2;

			new_array = new list_type [ allocation_size ];

			
			
			

			
			memcpy(new_array, listArray, list_size*sizeof(list_type));

			
			delete[] listArray;

			listArray = new_array;
		}

		
		
		

		
		memmove(listArray+position+1, listArray+position, (list_size-position)*sizeof(list_type));

		
		listArray[ position ] = input;

		++list_size;

	}


	template <class list_type>
		void List<list_type>::Insert( const list_type input )
	{
		

		if ( list_size == allocation_size )
		{
			
			list_type * new_array;

			if ( allocation_size == 0 )
				allocation_size = 16;
			else
				allocation_size *= 2;

			new_array = new list_type [ allocation_size ];

			
			
			

			
			memcpy(new_array, listArray, list_size*sizeof(list_type));

			
			delete[] listArray;

			listArray = new_array;
		}

		
		listArray[ list_size ] = input;

		++list_size;
	}

	template <class list_type>
		inline void List<list_type>::Replace( const list_type input, const list_type filler, const unsigned int position )
	{
		if ( ( list_size > 0 ) && ( position < list_size ) )
		{
			
			listArray[ position ] = input;
		}
		else
		{
			if ( position >= allocation_size )
			{
				
				list_type * new_array;
				allocation_size = position + 1;

				new_array = new list_type [ allocation_size ];

				

				
				

				
				memcpy(new_array, listArray, list_size*sizeof(list_type));

				
				delete[] listArray;

				listArray = new_array;
			}

			
			while ( list_size < position )
				listArray[ list_size++ ] = filler;

			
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
		void List<list_type>::RemoveAtIndex( const unsigned int position )
	{
#ifdef _DEBUG
		assert( position < list_size );
#endif

		if ( position < list_size )
		{
			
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
		
#ifdef _DEBUG
		assert(list_size>=num);
#endif
		list_size-=num;
	}

	template <class list_type>
		unsigned int List<list_type>::GetIndexOf( const list_type input )
	{
		for ( unsigned int i = 0; i < list_size; ++i )
			if ( listArray[ i ] == input )
				return i;

		return MAX_UNSIGNED_LONG;
	}

	template <class list_type>
		inline unsigned int List<list_type>::Size( void ) const
	{
		return list_size;
	}

	template <class list_type>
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

		
		
		

		
		memcpy(new_array, listArray, list_size*sizeof(list_type));

		
		delete[] listArray;

		listArray = new_array;
	}
	
} 

#endif
