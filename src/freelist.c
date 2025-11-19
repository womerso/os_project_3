/* freelist.c: Free List Implementation
 *
 * The FreeList is an unordered doubly-linked circular list containing all the
 * available memory allocations (memory that has been previous allocated and
 * can be re-used).
 **/

#include "malloc/counters.h"
#include "malloc/freelist.h"

/* Global Variables */

Block FreeList = {0, 0, &FreeList, &FreeList};

/* Functions */

/**
 * Search for an existing block in free list with at least the specified size
 * using the first fit algorithm.
 * @param   size    Amount of memory required.
 * @return  Pointer to existing block (otherwise NULL if none are available).
 **/
Block * free_list_search_ff(size_t size) {
    // TODO: Implement first fit algorithm
    Block * curr_node = FreeList.next;
    while (curr_node != &FreeList) {
        // printf("curr_node->size = %d, search size = %d\n", curr_node->size,size);
        if (curr_node->capacity >= size) {
            // printf("Returning node with size: %d\n", curr_node->size);
            return curr_node;
        }
        curr_node = curr_node->next;
    }

    return NULL;
}

/**
 * Search for an existing block in free list with at least the specified size
 * using the best fit algorithm.
 * @param   size    Amount of memory required.
 * @return  Pointer to existing block (otherwise NULL if none are available).
 **/
Block * free_list_search_bf(size_t size) {
    // TODO: Implement best fit algorithm
    int smallest_size = 99999;
    Block * smallest_node = NULL;
    Block * curr_node = FreeList.next;
    while (curr_node != &FreeList) {
        if(curr_node->capacity >= size && smallest_size > curr_node->capacity) {
            smallest_node = curr_node;
            smallest_size = curr_node->capacity;
        }
        curr_node = curr_node->next;
    }
    return smallest_node;
}

/**
 * Search for an existing block in free list with at least the specified size
 * using the worst fit algorithm.
 * @param   size    Amount of memory required.
 * @return  Pointer to existing block (otherwise NULL if none are available).
 **/
Block * free_list_search_wf(size_t size) {
    // TODO: Implement worst fit algorithm
    int largest_size = 0;
    Block * largest_node = NULL;
    Block * curr_node = FreeList.next;
    while (curr_node != &FreeList) {

        if(curr_node->capacity >= size &&  curr_node->capacity > largest_size) {
            largest_node = curr_node;
            largest_size = curr_node->capacity;
        }
        curr_node = curr_node->next;
    }
    return largest_node;
}

/**
 * Search for an existing block in free list with at least the specified size.
 *
 * Note, this is a wrapper function that calls one of the three algorithms
 * above based on the compile-time setting.
 *
 * @param   size    Amount of memory required.
 * @return  Pointer to existing block (otherwise NULL if none are available).
 **/
Block * free_list_search(size_t size) {
    Block * block = NULL;
#if     defined FIT && FIT == 0
    block = free_list_search_ff(size);
#elif   defined FIT && FIT == 1
    block = free_list_search_wf(size);
#elif   defined FIT && FIT == 2
    block = free_list_search_bf(size);
#endif

    // Update Counters
    if (block) {
        Counters[REUSES]++;
    }
    return block;
}

/**
 * Insert specified block into free list.
 *
 * Scan the free list for the first block whose address is after the given
 * input block and then insert the block into the free list in a manner that
 * ensures that the blocks in the free list are stored in ascending address
 * values (ie. the first block's address is less than the second block's
 * address, etc.).
 *
 * After inserting the block into the free list, attempt to merge block with
 * adjacent blocks.
 *
 * @param   block   Pointer to block to insert into free list.
 **/
void    free_list_insert(Block *block) {
    // TODO: Check that we have a valid block
    if (!block) {
        return;
    }

    // TODO: Insert the block into the free list such that it is in sorted
    // order by block address
    Block * curr_node = &FreeList;
    while(curr_node->next != &FreeList) {
        if ((intptr_t)curr_node->next > (intptr_t) block) {
            break;
        }
        curr_node = curr_node->next;
    }

    // TODO: Update next and prev pointer of block and its neighbors
    curr_node->next->prev = block;
    block->next = curr_node->next;
    block->prev = curr_node;
    curr_node->next = block;
    // TODO: Attempt to merge block with adjacent blocks
    bool a = block_merge(block->prev ,block);

    if(a){
        block = block->prev;
    }


    block_merge(block, block->next);
}

/**
 * Return length of free list.
 * @return  Length of the free list.
 **/
size_t  free_list_length() {
    // TODO: Implement free list length
    int count = 0;
    Block * curr_node = FreeList.next;
    while (curr_node != &FreeList) {
        count +=1;
        curr_node = curr_node->next;
    }
    return count;
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
