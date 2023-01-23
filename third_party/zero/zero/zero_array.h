#pragma once
#include <stdint.h>
#include <string.h>

typedef struct zero_dynarray_header_t {
    size_t size;
    size_t capacity;
    size_t type_size;
    uint8_t alignment_offset;
} zero_dynarray_header_t;

#ifndef zero_dynarray_malloc
#define zero_dynarray_malloc(x) malloc(x)
#endif

#ifndef zero_dynarray_free
#define zero_dynarray_free(x) free(x)
#endif

#ifndef zero_dynarray_realloc
#define zero_dynarray_realloc(x, y) realloc(x, y)
#endif

#define zero_aligned_dynarray( _zero_dynarray_type ) _zero_dynarray_type*
#define zero_dynarray( _zero_dynarray_type ) _zero_dynarray_type*
#define zero_dynarray_create( _zero_dynarray_type, _zero_dynarray_capacity ) (_zero_dynarray_type*) (zero_dynarray_create_impl(NULL, sizeof(_zero_dynarray_type), _zero_dynarray_capacity))
#define zero_dynarray_destroy( _zero_dynarray_ptr ) ( zero_dynarray_destroy_impl( (void*) _zero_dynarray_ptr ) )
#define zero_dynarray_resize( _zero_dynarray_ptr, size ) ( zero_dynarray_resize_impl( (void*) _zero_dynarray_ptr , size) )
#define zero_dynarray_header( _zero_dynarray_ptr ) ((zero_dynarray_header_t*) (((uint8_t*) _zero_dynarray_ptr) - sizeof(zero_dynarray_header_t)))
#define zero_dynarray_field( _zero_dynarray_ptr, _zero_dynarray_field) ( _zero_dynarray_ptr ? zero_dynarray_header( _zero_dynarray_ptr )->_zero_dynarray_field : 0 )
#define zero_dynarray_size( _zero_dynarray_ptr ) ( zero_dynarray_field(_zero_dynarray_ptr, size) )
#define zero_dynarray_capacity( _zero_dynarray_ptr ) ( zero_dynarray_field(_zero_dynarray_ptr, capacity) )
#define zero_dynarray_alignment_offset( _zero_dynarray_ptr ) ( zero_dynarray_field(_zero_dynarray_ptr, alignment_offset) )
#define zero_dynarray_is_full( _zero_dynarray_ptr ) ( zero_dynarray_size(_zero_dynarray_ptr) == zero_dynarray_capacity(_zero_dynarray_ptr) )
#define zero_dynarray_address( _zero_dynarray_header_ptr ) (void*) (((uint8_t*)_zero_dynarray_header_ptr) + sizeof(zero_dynarray_header_t));

#define zero_dynarray_foreach(_zero_dynarray_ptr, iter) for(size_t iter = 0; iter < zero_dynarray_capacity(_zero_dynarray_ptr); iter++)
// #define zero_dynarray_push( _zero_dynarray_ptr ) (
// #define zero_dynarray_pop( _zero_dynarray_ptr ) (_zero_dynarray_ptr

static void* zero_dynarray_create_impl(void *existing, size_t type_size, size_t capacity) {
    if(existing == NULL) {
        size_t buf_size = sizeof(zero_dynarray_header_t) + type_size * capacity;

#ifdef zero_dynarray_printf
        zero_dynarray_printf("Creating array of size: %i", buf_size);
#endif

        zero_dynarray_header_t* header = (zero_dynarray_header_t*) zero_dynarray_malloc(buf_size);
        memset((void*)header, 0, sizeof(zero_dynarray_header_t));
        
        header->capacity = capacity;
        header->type_size = type_size;

#ifdef zero_dynarray_printf
        if(header) {
            zero_dynarray_printf("array created!");
        } else {
            zero_dynarray_printf("array creation failed!");
        }
#endif

        return zero_dynarray_address(header);
    }
    return NULL;
}

static void zero_dynarray_destroy_impl( void *array ) {
    if(array) {
        zero_dynarray_free( (void*) zero_dynarray_header(array) );
    }
}

static void* zero_dynarray_resize_impl( void *array, size_t new_size ) {
    if(!array) return NULL;

    zero_dynarray_header_t *header = (zero_dynarray_header_t*) zero_dynarray_realloc( (void*) zero_dynarray_header(array), new_size);

    if(!header) return NULL;

    header->size = new_size;
    return zero_dynarray_address(header);
}