//
// Created by nick on 12/12/26.
//

#include "stdlib.h"
#include "stddef.h"
#include "syscall.h"
#include "string.h"

#define REQUEST_SIZE (64 * 1024 * 1024)
#define MINIMUM_BLOCK_SIZE (32)

typedef struct header {

    //this is, in fact, 16 byte aligned
    size_t size;
    size_t inUse;
} header;

header* getHeader(void* ptr) { return (header*)ptr - 1; }

static void* head = NULL;

void* newBlock(void* h, const size_t space) {

    ((header*)h)->size = space - sizeof(header);
    ((header*)h)->inUse = 0;
    return (char*)h + sizeof(header);
}

void* request() {

    void* region = b_syscall_mmap(NULL, REQUEST_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (region == (void*)-1) {

        b_syscall_write(2, "could not allocated requested memory", strlen("could not allocated requested memory"));
        b_syscall_write(2, "\n", strlen("\n"));
        b_syscall_exit(1);
    }
    return newBlock(region, REQUEST_SIZE);
}

void free(void *ptr) {

    if (ptr == NULL) { return; }

    // mark as free
    header* h = getHeader(ptr);
    h->inUse = 0;

    // add to beginning of head
    *(void**)ptr = head;
    head = ptr;
}

void* malloc(size_t size) {

    if (size > REQUEST_SIZE - sizeof(header)) { return NULL; }

    // round up size
    size = (size + 15) & ~15;
    //clamp to 16
    if (size < 16) { size = 16; }

    // find next block
    void** link = &head;
    while (*link != NULL && getHeader(*link)->size < size) { link = (void**)*link; }

    // no block found
    if (*link == NULL) {

        void* fresh = request();
        *(void**)fresh = NULL;
        *link = fresh;
    }

    void* ptr = *link;
    header* h = getHeader(ptr);
    void* old = *(void**)ptr; // save before returning

    // check for unsigned subtraction overflow and minimum block size
    if (h->size >= size + MINIMUM_BLOCK_SIZE) {

        // split block
        void* extra = newBlock((char*)ptr + size, h->size - size);

        // move next block to head
        *(void**)extra = old;
        *link = extra;

        // shrink newly allocated block
        h->size = size;
    }
    else {

        *link = old;
    }

    getHeader(ptr)->inUse = 1;

    return ptr;
}