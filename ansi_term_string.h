#ifndef _ANSI_TERM_STR_H
#define _ANSI_TERM_STR_H

#include <stdarg.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
  char *items;
  size_t len;
  size_t cap;
} Ansi_Term_String_Builder;

typedef struct {
  const char *data;
  size_t len;
} Ansi_Term_String;

#define Ansi_Term_Str_Fmt "%.*s"
#define Ansi_Term_Str_Arg(str) (int)(str).len, (str).data
#define Ansi_Term_SB_Arg(str)  (int)(str).len, (str).items

#define ansi_term_str_free(str)  \
do {                             \
  if ((str).data) {              \
    free((str).data);            \
    (str).data = NULL;           \
    (str).len = 0;               \
  }                              \
} while (0)

#define ansi_term_sb_free(sb) \
do {                          \
  if ((sb)->items) {          \
    free((sb)->items);        \
    (sb)->items = NULL;       \
    (sb)->len = 0;            \
    (sb)->cap = 0;            \
  }                           \
} while (0)

bool ansi_term_sb_append_char(Ansi_Term_String_Builder *sb, char c);
bool ansi_term_sb_append_buf(Ansi_Term_String_Builder *sb, const char *buf, size_t buf_len);

bool ansi_term_sb_appendf(Ansi_Term_String_Builder *sb, const char *fmt, ...);

#define ansi_term_sb_append_str(sb, str)   ansi_term_sb_append_buf(sb, (str).data, (str).len)
#define ansi_term_sb_append_sb(dst, src)   ansi_term_sb_append_buf(dst, (src).items, (src).len)
#define ansi_term_sb_append_null(sb)       ansi_term_sb_append_char(sb, 0)

#define ansi_term_str_from_sb(sb) ((Ansi_Term_String){ .data = (sb)->items, .len = (sb)->len })

Ansi_Term_String ansi_term_str_trim_left(Ansi_Term_String str);
Ansi_Term_String ansi_term_str_trim_right(Ansi_Term_String str);
Ansi_Term_String ansi_term_str_trim(Ansi_Term_String str);

Ansi_Term_String ansi_term_str_substr(Ansi_Term_String str, size_t start_index, size_t end_index);

Ansi_Term_String ansi_term_str_strip_prefix_buf(Ansi_Term_String str, const char *prefix_buf, size_t prefix_len);
Ansi_Term_String ansi_term_str_strip_suffix_buf(Ansi_Term_String str, const char *suffix_buf, size_t suffix_len);

Ansi_Term_String ansi_term_str_from_zstr(const char *zstr);


bool ansi_term_str_starts_with_buf(Ansi_Term_String sv, const char *prefix_buf, size_t prefix_len);
#define ansi_term_str_starts_with_zstr(sv, prefix_zstr) ansi_term_str_starts_with_buf(sv, prefix_zstr, strlen(prefix_zstr))
#define ansi_term_str_starts_with_sv(sv, prefix_sv) ansi_term_str_starts_with_buf(sv, (prefix_sv).data, (prefix_sv).len)

bool ansi_term_str_eq(Ansi_Term_String a, Ansi_Term_String b);

#endif // _ANSI_TERM_STR_H

#ifdef ANSI_TERM_STR_IMPLEMENTATION

#include <string.h>

bool ansi_term_sb_append_char(Ansi_Term_String_Builder *sb, char c) {
  if (sb->len == sb->cap) {
    size_t cap = sb->cap == 0 ? 256 : sb->cap*2;
    void *ptr = realloc(sb->items, cap);
    if (!ptr) return false;
    sb->items = (char*)ptr;
    sb->cap = cap;
  }

  sb->items[sb->len++] = c;
  return true;
}

bool ansi_term_sb_append_buf(Ansi_Term_String_Builder *sb, const char *buf, size_t buf_len) {
  if (sb->len + buf_len >= sb->cap) {
    size_t cap = sb->cap == 0 ? 256 : sb->cap*2;
    while (cap <= sb->len + buf_len) {
      cap = cap * 2;
    }
    void *ptr = realloc(sb->items, cap);
    if (!ptr) return false;
    sb->items = (char*)ptr;
    sb->cap = cap;
  }

  for (size_t i = 0; i < buf_len; ++i) {
    sb->items[sb->len++] = buf[i];
  }

  return true;
}

bool ansi_term_sb_appendf(Ansi_Term_String_Builder *sb, const char *fmt, ...) {
  va_list vargs;
  va_start(vargs, fmt);
  int n = vsnprintf(NULL, 0, fmt, vargs);
  va_end(vargs);
  if (n < 0) return false;

  if (n == 0) return true;

  if (sb->cap < sb->len + n) {
    size_t cap = sb->cap == 0 ? 256 : sb->cap*2;
    while (cap < sb->len + n) {
      cap = cap * 2;
    }
    void *ptr = realloc(sb->items, cap);
    if (!ptr) return false;
    sb->items = (char*)ptr;
    sb->cap = cap;
  }

  va_start(vargs, fmt);
  vsnprintf(sb->items + sb->len, sb->cap - sb->len, fmt, vargs);
  va_end(vargs);

  return true;
}


static inline char ansi_term_str_char_is_space(char c) {
  return c == 0 || c == ' ' || c == '\f' || c == '\n' || c == '\r' || c == '\t' || c == '\v';
}

Ansi_Term_String ansi_term_str_trim_left(Ansi_Term_String str) {
  if (str.data == NULL || str.len == 0) return (Ansi_Term_String) {0};

  while (ansi_term_str_char_is_space(str.data[0])) {
    str.data += 1;
    str.len  -= 1;
  }

  return str;
}

Ansi_Term_String ansi_term_str_trim_right(Ansi_Term_String str) {
  if (str.data == NULL || str.len == 0) return (Ansi_Term_String) {0};

  while (ansi_term_str_char_is_space(str.data[str.len-1])) {
    str.len -= 1;
  }

  return str;
}

Ansi_Term_String ansi_term_str_trim(Ansi_Term_String str) {
  return ansi_term_str_trim_right(ansi_term_str_trim_left(str));
}

Ansi_Term_String ansi_term_str_from_zstr(const char *zstr) {
  size_t len = strlen(zstr);
  return (Ansi_Term_String) { .data = zstr, .len = len };
}

Ansi_Term_String ansi_term_str_substr(Ansi_Term_String str, size_t start_index, size_t end_index) {
  str.data += start_index;
  str.len = end_index - start_index;
  return str;
}

bool ansi_term_str_eq(Ansi_Term_String a, Ansi_Term_String b) {
  if (a.len != b.len) return false;

  for (size_t i = 0; i < a.len; ++i) {
    if (a.data[i] != b.data[i]) return false;
  }

  return true;
}

Ansi_Term_String ansi_term_str_strip_prefix_buf(Ansi_Term_String str, const char *prefix_buf, size_t prefix_len) {
  if (str.len < prefix_len) return str;

  bool has_prefix = true;
  for (size_t i = 0; i < prefix_len; ++i) {
    if (str.data[i] != prefix_buf[i]) {
      has_prefix = false;
      break;
    }
  }

  if (has_prefix) {
    str.data += prefix_len;
    str.len  -= prefix_len;
  }

  return str;
}

Ansi_Term_String ansi_term_str_strip_suffix_buf(Ansi_Term_String str, const char *suffix_buf, size_t suffix_len) {
  if (str.len < suffix_len) return str;

  bool has_suffix = true;
  for (size_t i = 0; i < suffix_len; ++i) {
    if (str.data[i] != suffix_buf[i]) {
      has_suffix = false;
      break;
    }
  }

  if (has_suffix) {
    str.data += suffix_len;
    str.len  -= suffix_len;
  }

  return str;
}

bool ansi_term_str_starts_with_buf(Ansi_Term_String sv, const char *prefix_buf, size_t prefix_len) {
  if (prefix_buf == NULL) return false;
  if (sv.len < prefix_len) return false;
  
  size_t i = 0;
  while (i < prefix_len) {
    if (prefix_buf[i] == 0) break;
    if (prefix_buf[i] != sv.data[i]) return false;
  }

  return true;
}

#endif // ANSI_TERM_IMPLEMENTATION

