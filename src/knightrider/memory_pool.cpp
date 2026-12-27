#include "davi_memory.h"

template <class T>
inline const T& Max(const T& p_a, const T& p_b)
{
    return p_a < p_b ? p_b : p_a;
}

// FUNCTION: KNIGHTRIDER 0x004e0d90
void MemoryBucket::AddBlock(MemoryBlock* p_block)
{
    p_block->m_next = m_blocks;
    m_blocks = p_block;
    for (int i = 0; i < p_block->m_size / m_itemSize; i++) {
        Return((char*) p_block->m_memory + i * m_itemSize);
    }
}

inline MemoryBlock* NewBlock(int p_size)
{
    MemoryBlock* block = new MemoryBlock;
    block->m_memory = DefaultAllocate(p_size);
    block->m_size = p_size;
    return block;
}

inline void MemoryBucket::Grow()
{
    AddBlock(NewBlock(m_blockSize));
    if (m_maxBlocks > 0) {
        m_maxBlocks--;
    }
}

inline void* MemoryBucket::Take()
{
    void* item = m_free.Pop();
    if (!item) {
        if (m_maxBlocks != 0) {
            Grow();
        }
        item = m_free.Pop();
    }
    return item;
}

// TEMPLATE: KNIGHTRIDER 0x004ca640
// MemoryBlock::MemoryBlock

// FUNCTION: KNIGHTRIDER 0x004e0de0
MemoryPool::MemoryPool(int p_smallest, int p_count, int p_step)
{
    m_count = p_count;
    m_smallest = p_smallest;
    m_step = p_step;
    m_buckets = new MemoryBucket*[m_count];
    for (int i = 0; i < m_count; i++) {
        int itemSize = m_smallest + i * p_step;
        int blockSize = Max(2048, itemSize * 10);
        if (blockSize % itemSize) {
            blockSize += itemSize - blockSize % itemSize;
        }
        m_buckets[i] = new MemoryBucket(itemSize, -1, blockSize);
    }
}

// FUNCTION: KNIGHTRIDER 0x004e0eb0
void* MemoryPool::Allocate(int p_size)
{
    int index = BucketOf(p_size);
    if (index < m_count) {
        return m_buckets[index]->Take();
    }
    return DefaultAllocate(p_size);
}

// FUNCTION: KNIGHTRIDER 0x004e0fa0
void* MemoryPool::Allocate(int p_size, int* p_given)
{
    int index = BucketOf(p_size);
    void* block;
    if (index < m_count) {
        block = TakeFrom(index);
        if (block) {
            *p_given = ItemSizeOf(index);
        }
    }
    else {
        block = DefaultAllocate(p_size);
        if (block) {
            *p_given = p_size;
        }
    }
    return block;
}

// FUNCTION: KNIGHTRIDER 0x004e1090
void MemoryPool::Free(void* p_block, int p_size)
{
    if (p_block) {
        int index = BucketOf(p_size);
        if (index < m_count) {
            m_buckets[index]->Return(p_block);
        }
        else {
            DefaultFree(p_block);
        }
    }
}
