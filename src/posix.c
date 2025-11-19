/* posix.c: POSIX API Implementation */

#include "malloc/counters.h"
#include "malloc/freelist.h"

#include <assert.h>
#include <string.h>

/**
 * Allocate specified amount memory.
 * @param   size    Amount of bytes to allocate.
 * @return  Pointer to the requested amount of memory.
 **/
void *malloc(size_t size) {
    // Initialize counters
    init_counters();

    // Handle empty size
    if (!size) {
        return NULL;
    }

    // TODO: Search free list for any available block with matching size, split
    // and detach if found, otherwise allocate a new block
    Block *block = free_list_search(size);
    if (!block){
        block = block_allocate(size);
    } else {
        block = block_split(block, size);
        block = block_detach(block);   
        
    }
    

    // Could not find free block or allocate a block, so just return NULL
    if (!block) {
        return NULL;
    }

    // Check if allocated block makes sense
    assert(block->capacity >= block->size);
    assert(block->size     == size);
    assert(block->next     == block);
    assert(block->prev     == block);

    // Update Counters
    Counters[MALLOCS]++;
    Counters[REQUESTED] += size;

    // Return data address associated with block
    return block->data;
}

/**
 * Release previously allocated memory.
 * @param   ptr     Pointer to previously allocated memory.
 **/
void free(void *ptr) {
    if (!ptr) {
        return;
    }

    // Update Counters
    Counters[FREES]++;

    // TODO: Try to release block, otherwise insert it into the free list
    Block * n_p = BLOCK_FROM_POINTER(ptr);
    if(!block_release(n_p)) {
        free_list_insert(n_p);
    }
}

/**
 * Allocate memory with specified number of elements and with each element set
 * to 0.
 * @param   nmemb   Number of elements.
 * @param   size    Size of each element.
 * @return  Pointer to requested amount of memory.
 **/
void *calloc(size_t nmemb, size_t size) {
    // TODO: Implement calloc using malloc and memset
    void * ptr = malloc(size * nmemb);
    if (!ptr) {
        return NULL;
    }
    memset(ptr, 0, size*nmemb);

    // Update Counters
    Counters[CALLOCS]++;

    return ptr;
}

/**
 * Reallocate memory with specified size.
 * @param   ptr     Pointer to previously allocated memory.
 * @param   size    Amount of bytes to allocate.
 * @return  Pointer to requested amount of memory.
 **/
void *realloc(void *ptr, size_t size) {
    // TODO: Implement realloc using malloc and memcpy
    if (!ptr) {
        return malloc(size);
    }
    if(size == 0){
        free(ptr);
        return NULL;
    }
    void * n_ptr = malloc(size);
    if (n_ptr == NULL) {
        return NULL;
    }
    Block * p_b = BLOCK_FROM_POINTER(ptr);
    
    size_t copy_size = (p_b->size < size) ? p_b->size : size;

    memcpy(n_ptr, ptr, copy_size);
    free(ptr);

    // Update Counters
    Counters[REALLOCS]++;

    return n_ptr;
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
