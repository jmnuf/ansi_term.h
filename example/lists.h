#ifndef _LISTS_H
#define _LISTS_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#ifndef LISTS_INIT_CAP
#  define LISTS_INIT_CAP 256
#endif // LISTS_INIT_CAP

#ifndef LISTS_REALLOC
#  define LISTS_REALLOC(ptr, sz) realloc(ptr, sz)
#endif // LISTS_REALLOC

#define lists_simp_struct(T) \
struct {                     \
  T *items;                  \
  size_t len;                \
  size_t cap;                \
}

#define lists_def_struct(T, Name) \
typedef struct {                  \
  T *items;                       \
  size_t len;                     \
  size_t cap;                     \
} Name

#define lists_reserve(l, expected_capacity)                                       \
do {                                                                              \
  if (expected_capacity > (l)->cap) {                                             \
    size_t ncap = (l)->cap;                                                       \
    if (ncap == 0) ncap = LISTS_INIT_CAP;                                         \
    while (expected_capacity > ncap) ncap *= 2;                                   \
    void *ptr = LISTS_REALLOC((l)->items, ncap*sizeof(*(l)->items));              \
    if (ptr == NULL) {                                                            \
      fputs("OutOfMemory: Failed to reserve space for list", stderr);             \
      exit(1);                                                                    \
    }                                                                             \
    (l)->cap = ncap;                                                              \
    (l)->items = ptr;                                                             \
  }                                                                               \
} while (0)

#define lists_push(l, val)                                                        \
do {                                                                              \
  lists_reserve(l, (l)->len+1);                                                   \
  (l)->items[(l)->len++] = val;                                                   \
} while (0)

#define lists_first(l) (l)-items[0]
#define lists_last(l)  (l)-items[(l)->len-1]
#define lists_try_first(l) ((l)->len == 0 ? NULL : (l)->items)
#define lists_try_last(l)  ((l)->len == 0 ? NULL : (l)->items + ((l)->len-1))
#define lists_foreach(T, it, l) for(T *it = (l)->items; it < (l)->items + (l)->len; ++it)
#define lists_foreach_offset(T, it, l, off) for(T *it = (l)->items + off; it < (l)->items + (l)->len; ++it)
#define lists_foreach_reversed(T, it, l) for(T *it = (l)->items + ((l)->len-1); it >= (l)->items; --it)
#define lists_foreach_reversed_offset(T, it, l, off) for(T *it = (l)->items + ((l)->len-1-off); it >= (l)->items; --it)

#define lists_mswap(l, i, j)             \
do {                                     \
  size_t n = sizeof(*(l)->items);        \
  void *tmp = malloc(n);                 \
  memcpy(tmp, (l)->items + i, n);        \
  memcpy((l)->items+i, (l)->items+j, n); \
  memcpy((l)->items+j, tmp, n);          \
  free(tmp)                              \
} while (0)

#define lists_pop(l) (l)->items[--(l)->len]


#define lists_remove_unordered(l, i)          \
do {                                          \
  if (0 <= i && i < (l)->len) {               \
    (l)->items[i] = (l)->items[(l)->len-1];   \
    (l)->len--;                               \
  }                                           \
} while (0)


#define lists_remove_ordered(l, I)               \
do {                                             \
  if (0 <= I && I < (l)->len) {                  \
    for (size_t i = I; i < (l)->len - 1; ++i) {  \
      (l)->items[i] = (l)->items[i + 1];         \
    }                                            \
    (l)->len--;                                  \
  }                                              \
} while (0)

#endif // _ANSI_TERM_LIST_H
