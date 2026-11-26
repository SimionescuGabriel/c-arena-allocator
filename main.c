#include "arena.h"
#include <assert.h>
#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
  // 1. Verify creation
  Arena arena = arena_create(1024);
  assert(arena.first_adress != NULL);
  assert(arena.capacity == 1024);
  assert(arena.offset == 0);
  printf("[PASS] Arena created at %p (capacity: %zu)\n",
         (void *)arena.first_adress, arena.capacity);

  // 2. Verify alignment and padding with mixed types
  char *c = arena_alloc(&arena, sizeof(char), alignof(char));
  assert(c != NULL);
  assert(arena.offset == 1);
  *c = 'G';

  int64_t *big_num = arena_alloc(&arena, sizeof(int64_t), alignof(int64_t));
  assert(big_num != NULL);
  assert((uintptr_t)big_num % alignof(int64_t) == 0);
  assert(arena.offset == 16);
  *big_num = 0x1122334455667788;

  // 3. Verify values didn't overwrite each other
  assert(*c == 'G');
  assert(*big_num == 0x1122334455667788);
  printf("[PASS] Alignment & data integrity verified (offset: %zu)\n",
         arena.offset);

  // 4. Verify out-of-capacity protection
  void *too_big = arena_alloc(&arena, 1009, alignof(max_align_t));
  assert(too_big == NULL);
  assert(arena.offset == 16);
  printf("[PASS] Overflow guard verified (rejected oversized allocation)\n");

  // 5. Verify reset rewinds offset and reuses memory
  arena_reset(&arena);
  assert(arena.offset == 0);

  int *reused = arena_alloc(&arena, sizeof(int), alignof(int));
  assert((uint8_t *)reused == arena.first_adress);
  assert(arena.offset == sizeof(int));
  printf("[PASS] Reset verified (reused base address %p)\n", (void *)reused);

  // 6. Verify destroy (and safe double-destroy)
  arena_destroy(&arena);
  assert(arena.first_adress == NULL);
  assert(arena.capacity == 0);
  assert(arena.offset == 0);

  arena_destroy(&arena);
  printf("[PASS] Destroy & double-destroy safety verified\n");

  return 0;
}
