#pragma once
#include <stdint.h>
#include <string.h>

typedef struct zero_buffer_header_t {
    size_t size;
    size_t capacity;
    size_t type_size;
    uint8_t alignment_offset;
} zero_buffer_header_t;

#ifndef zero_buffer_malloc
#define zero_buffer_malloc(x) malloc(x)
#endif

#ifndef zero_buffer_free
#define zero_buffer_free(x) free(x)
#endif

#ifndef zero_buffer_realloc
#define zero_buffer_realloc(x, y) realloc(x, y)
#endif

#define zero_aligned_buffer( _zero_buffer_type ) _zero_buffer_type*
#define zero_buffer( _zero_buffer_type ) _zero_buffer_type*
#define zero_buffer_create( _zero_buffer_type, _zero_buffer_capacity ) (_zero_buffer_type*) (zero_buffer_create_impl(NULL, sizeof(_zero_buffer_type), _zero_buffer_capacity))
#define zero_buffer_destroy( _zero_buffer_ptr ) ( zero_buffer_destroy_impl( (void*) _zero_buffer_ptr ) )
#define zero_buffer_resize( _zero_buffer_ptr, size ) ( zero_buffer_resize_impl( (void*) _zero_buffer_ptr , size) )
#define zero_buffer_header( _zero_buffer_ptr ) ((zero_buffer_header_t*) (((uint8_t*) _zero_buffer_ptr) - sizeof(zero_buffer_header_t)))
#define zero_buffer_field( _zero_buffer_ptr, _zero_buffer_field) ( _zero_buffer_ptr ? zero_buffer_header( _zero_buffer_ptr )->_zero_buffer_field : 0 )
#define zero_buffer_size( _zero_buffer_ptr ) ( zero_buffer_field(_zero_buffer_ptr, size) )
#define zero_buffer_capacity( _zero_buffer_ptr ) ( zero_buffer_field(_zero_buffer_ptr, capacity) )
#define zero_buffer_alignment_offset( _zero_buffer_ptr ) ( zero_buffer_field(_zero_buffer_ptr, alignment_offset) )
#define zero_buffer_is_full( _zero_buffer_ptr ) ( zero_buffer_size(_zero_buffer_ptr) == zero_buffer_capacity(_zero_buffer_ptr) )
#define zero_buffer_address( _zero_buffer_header_ptr ) (void*) (((uint8_t*)_zero_buffer_header_ptr) + sizeof(zero_buffer_header_t));

#define zero_buffer_foreach(_zero_buffer_ptr, iter) for(size_t iter = 0; iter < zero_buffer_capacity(_zero_buffer_ptr); iter++)
// #define zero_buffer_push( _zero_buffer_ptr ) (
// #define zero_buffer_pop( _zero_buffer_ptr ) (_zero_buffer_ptr

static void* zero_buffer_create_impl(void *existing, size_t type_size, size_t capacity) {
    if(existing == NULL) {
        size_t buf_size = sizeof(zero_buffer_header_t) + type_size * capacity;

#ifdef zero_buffer_printf
        zero_buffer_printf("Creating buffer of size: %i", buf_size);
#endif

        zero_buffer_header_t* header = (zero_buffer_header_t*) zero_buffer_malloc(buf_size);
        memset((void*)header, 0, sizeof(zero_buffer_header_t));
        
        header->capacity = capacity;
        header->type_size = type_size;

#ifdef zero_buffer_printf
        if(header) {
            zero_buffer_printf("Buffer created!");
        } else {
            zero_buffer_printf("Buffer creation failed!");
        }
#endif

        return zero_buffer_address(header);
    }
    return NULL;
}

static void zero_buffer_destroy_impl( void *buffer ) {
    if(buffer) {
        zero_buffer_free( (void*) zero_buffer_header(buffer) );
    }
}

static void* zero_buffer_resize_impl( void *buffer, size_t new_size ) {
    if(!buffer) return NULL;

    zero_buffer_header_t *header = (zero_buffer_header_t*) zero_buffer_realloc( (void*) zero_buffer_header(buffer), new_size);

    if(!header) return NULL;

    header->size = new_size;
    return zero_buffer_address(header);
}