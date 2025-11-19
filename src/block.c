/* block.c: Block Structure */

#include "malloc/block.h"
#include "malloc/counters.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

/**
 * Allocate a new block on the heap using sbrk:
 *
 *  1. Determined aligned amount of memory to allocate.
 *  2. Allocate memory on the heap.
 *  3. Set allocated block properties.
 *
 * @param   size    Number of bytes to allocate.
 * @return  Pointer to data portion of newly allocate block.
 **/
Block * block_allocate(size_t size) {
    // Allocate block
    intptr_t allocated = sizeof(Block) + ALIGN(size);
    Block *  block     = sbrk(allocated);
    if (block == SBRK_FAILURE) {
        return NULL;
    }

    // Record block information
    block->capacity = ALIGN(size);
    block->size     = size;
    block->prev     = block;
    block->next     = block;

    // Update counters
    Counters[HEAP_SIZE] += allocated;
    Counters[BLOCKS]++;
    Counters[GROWS]++;
    return block;
}

/**
 * Attempt to release memory used by block to heap:
 *
 *  1. If the block is at the end of the heap.
 *  2. The block allocation meets the trim threshold.
 *
 * @param   block   Pointer to block to release.
 * @return  Whether or not the release completed successfully.
 **/
bool    block_release(Block *block) {
    size_t allocated = 0;

    // TODO: Check if block is at the end of the heap or if allocation size
    // meets trim threshold
    if (!block) {
        return false;
    }
    if (block->capacity + sizeof(Block) < TRIM_THRESHOLD) {
        return false;
    }
    if((intptr_t)block + sizeof(Block) + (intptr_t)block->capacity != (intptr_t)sbrk(0)) {
        return false;
    }
    // TODO: Shrink heap
    allocated =sizeof(Block) + block->capacity;

    sbrk(-allocated);

    // Update counters
    Counters[BLOCKS]--;
    Counters[SHRINKS]++;
    Counters[HEAP_SIZE] -= allocated;

    return true;
}

/**
 * Detach specified block from its neighbors.
 *
 * @param   block   Pointer to block to detach.
 * @return  Pointer to detached block.
 **/
Block * block_detach(Block *block) {
    // TODO: Detach block from neighbors by updating previous and next block
    if (block->prev != block && block->next != block){
        Block * prev_block = block->prev;
        Block * next_block =block->next;
        prev_block->next = next_block;
        next_block->prev = prev_block;

        block->next = block;
        block->prev = block;
    }
    
    return block;
}

/**
 * Attempt to merge source block into destination.
 *
 *  1. Compute end of destination and start of source.
 *
 *  2. If they both match, then merge source into destination by giving the
 *  destination all of the memory allocated to source.
 *
 *  3. Update references from and to destination block appropriately.
 *
 * @param   dst     Destination block we are merging into.
 * @param   src     Source block we are merging from.
 * @return  Whether or not the merge completed successfully.
 **/
bool    block_merge(Block *dst, Block *src) {
    // TODO: Compare end of dst to start of src
    size_t dst_end = (intptr_t)dst + dst->capacity + sizeof(Block);
    size_t src_start = (intptr_t)src;

    // TODO: Merge by modifying appropriate dst and src attributes
    if (dst_end == src_start) {
        
        dst->capacity += sizeof(Block) + src->capacity;
        // dst->size += src->size;
        src->next->prev = dst;
        dst->next = src->next;
    }
    else {
        return false;
    }

    // Update Counters
    Counters[MERGES]++;
    Counters[BLOCKS]--;

    return true;
}

/**
 * Attempt to split block with the specified size:
 *
 *  1. Check if block capacity is sufficient for requested aligned size and
 *  header Block.
 *
 *  2. Split specified block into two blocks.
 *
 * Note: Set block size to specified size even if a split does not occur.
 *
 * @param   block   Pointer to block to split into two separate blocks.
 * @param   size    Desired size of the first block after split.
 * @return  Pointer to original block (regardless if it was split or not).
 **/
Block * block_split(Block *block, size_t size) {
    // TODO: Check if block is valid and has enough capacity
    if(!block){
        return block;
    }
    if(block->capacity <= ALIGN(size) + sizeof(Block)) {
        block->size = size;
        return block;
    }

    // TODO: Split block by imposing new block and updating appropriate
    // attributes of original and new block
    // Block * new_block 

    Block * new_block = (Block *)((intptr_t)block  + ALIGN(size) + sizeof(Block));

    new_block->size = 0;
    new_block->capacity = block->capacity - ALIGN(size) - sizeof(Block);
    block->capacity = ALIGN(size);
    block->size= size;

    new_block->next = block->next;
    new_block->prev = block;
    block->next->prev = new_block;
    block->next = new_block;
    // Update Counters
    Counters[SPLITS]++;
    Counters[BLOCKS]++;

    return block;
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
