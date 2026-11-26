#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t *first_adress;
    size_t capacity;
    size_t offset;
} Arena;

Arena arena_create(size_t n);
void *arena_alloc(Arena *arena, size_t var_size, size_t alignment);
void arena_reset(Arena *arena);
void arena_destroy(Arena *arena);

#endif // ARENA_H
