#ifndef __MEMORY_POOL_H
#define __MEMORY_POOL_H

#include "DS_List.h"
#include <assert.h>

namespace DataStructures
{
	template <class MemoryBlockType>
	class MemoryPool
	{
	public:
		MemoryPool();
		~MemoryPool();
		void Preallocate(unsigned numElements);
		MemoryBlockType *Allocate(void);
		void Release(MemoryBlockType *m);
		void Clear(void);
	protected:
		int blocksOut;
		DataStructures::List<MemoryBlockType*> pool;
	};

	template<class MemoryBlockType>

	// 0x00046040
	// 0x000287b0
	MemoryPool<MemoryBlockType>::MemoryPool()
	{
#ifdef _DEBUG
		blocksOut=0;
#endif
	}
	template<class MemoryBlockType>

	// 0x00046050
	// 0x000287c0
	MemoryPool<MemoryBlockType>::~MemoryPool()
	{
#ifdef _DEBUG
		assert(blocksOut==0);
#endif
		unsigned i;
		for (i=0; i < pool.Size(); i++)
			delete pool[i];
	}

	template<class MemoryBlockType>

	// 0x000460c0
	void MemoryPool<MemoryBlockType>::Preallocate(unsigned numElements)
	{
		unsigned i;
		for (i=pool.Size(); i < numElements; i++)
		{
			pool.Insert(new MemoryBlockType);
		}
	}

	template<class MemoryBlockType>

	// 0x00046100
	// 0x00028830
	MemoryBlockType* MemoryPool<MemoryBlockType>::Allocate(void)
	{
#ifdef _DEBUG
		blocksOut++;
#endif
		if (pool.Size()==0)
			return new MemoryBlockType;
		else
		{
			MemoryBlockType* out;
			out=pool[pool.Size()-1];
			pool.Del();
			return out;
		}
	}
	template<class MemoryBlockType>

	// 0x00046120
	// 0x00028850
	void MemoryPool<MemoryBlockType>::Release(MemoryBlockType *m)
	{
		pool.Insert(m);
#ifdef _DEBUG
		assert(blocksOut>0);
		blocksOut--;
#endif
	}
	template<class MemoryBlockType>

	void MemoryPool<MemoryBlockType>::Clear(void)
	{
#ifdef _DEBUG
		assert(blocksOut==0);
#endif
		unsigned i;
		for (i=0; i < pool.Size(); i++)
			delete pool[i];
		pool.Clear();
	}
}

#endif
