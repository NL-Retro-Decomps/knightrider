#ifndef DAVI_MEMORY_H
#define DAVI_MEMORY_H

// Pools for small blocks of memory. The names are ours.

// A piece of memory that a bucket has cut into items.
struct MemoryBlock {
    MemoryBlock() : m_memory(0), m_size(0), m_next(0) {}

    void* m_memory;      // 0x00
    int m_size;          // 0x04
    MemoryBlock* m_next; // 0x08
};

// Free items. Each starts with a pointer to the next one.
struct MemoryFreeList {
    MemoryFreeList() : m_first(0) {}

    void Push(void* p_item)
    {
        *(void**) p_item = m_first;
        m_first = p_item;
    }
    void* Pop()
    {
        void* item = m_first;
        if (item) {
            m_first = *(void**) item;
            return item;
        }
        return 0;
    }

    void* m_first; // 0x00
};

// Items of one size.
class MemoryBucket {
public:
    MemoryBucket(int p_itemSize, int p_maxBlocks, int p_blockSize)
        : m_blocks(0), m_itemSize(p_itemSize), m_maxBlocks(p_maxBlocks), m_blockSize(p_blockSize)
    {
    }

    void AddBlock(MemoryBlock* p_block);
    void Grow();
    void* Take();
    void Return(void* p_item) { m_free.Push(p_item); }
    int ItemSize() const { return m_itemSize; }

private:
    MemoryBlock* m_blocks; // 0x00
    MemoryFreeList m_free; // 0x04
    int m_itemSize;        // 0x08
    int m_maxBlocks;       // 0x0c  -1: no limit
    int m_blockSize;       // 0x10
};

// A row of buckets, each m_step bytes larger than the one before. Larger blocks come from the allocator.
class MemoryPool {
public:
    MemoryPool(int p_smallest, int p_count, int p_step);

    void* Allocate(int p_size);
    void* Allocate(int p_size, int* p_given);
    void Free(void* p_block, int p_size);

private:
    int BucketOf(int p_size) const
    {
        if (p_size <= m_smallest) {
            return 0;
        }
        int index = (p_size - m_smallest) / m_step;
        if ((p_size - m_smallest) % m_step != 0) {
            index++;
        }
        return index;
    }

    void* TakeFrom(int p_index) { return m_buckets[p_index]->Take(); }
    int ItemSizeOf(int p_index) const { return m_buckets[p_index]->ItemSize(); }

    MemoryBucket** m_buckets; // 0x00
    int m_count;              // 0x04
    int m_smallest;           // 0x08
    int m_step;               // 0x0c
};

// The two pools of the game: up to 24 bytes, and larger.
class DaviMemory {
public:
    DaviMemory() : m_small(new MemoryPool(4, 10, 4)), m_large(new MemoryPool(16, 5, 16)) {}

    static DaviMemory* Create();
    static DaviMemory* Get()
    {
        if (!s_instance) {
            return Create();
        }
        return s_instance;
    }

    void* Allocate(int p_size, int* p_given);
    void* Allocate(int p_size);
    void Free(void* p_block, int p_size);

private:
    static DaviMemory* s_instance;

    MemoryPool* m_small; // 0x00
    MemoryPool* m_large; // 0x04
};

// In davi_allocator.cpp
void* DefaultAllocate(int p_size);
void DefaultFree(void* p_block);

#endif
