#include "arena.h"
#include <string.h>
#include <sys/mman.h>

Arena arena_create(size_t n) {
  Arena arena;
  void *ptr =
      mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

  if (ptr == MAP_FAILED) {
    arena.first_adress = NULL;
    arena.capacity = 0;
    arena.offset = 0;
    return arena;
  }

  arena.first_adress = ptr;
  arena.capacity = n;
  arena.offset = 0;
  return arena;
}

void *arena_alloc(Arena *arena, size_t var_size, size_t alignment) {
  if (arena == NULL || arena->first_adress == NULL || var_size == 0) {
    return NULL;
  }

  uintptr_t current_addr = (uintptr_t)(arena->first_adress + arena->offset);
  uintptr_t aligned_addr = (current_addr + (alignment - 1)) & ~(alignment - 1);
  size_t aligned_offset =
      (size_t)(aligned_addr - (uintptr_t)arena->first_adress);

  if (aligned_offset > arena->capacity ||
      var_size > arena->capacity - aligned_offset) {
    return NULL;
  }

  arena->offset = aligned_offset + var_size;
  return arena->first_adress + aligned_offset;
}

void arena_reset(Arena *arena) {
  if (arena != NULL) {
    arena->offset = 0;
  }
  memset(arena->first_adress, 0, arena->capacity);
}

void arena_destroy(Arena *arena) {
  if (arena == NULL) {
    return;
  }

  if (arena->first_adress != NULL) {
    munmap(arena->first_adress, arena->capacity);
  }

  arena->first_adress = NULL;
  arena->capacity = 0;
  arena->offset = 0;
}
