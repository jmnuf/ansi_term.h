#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define shift(count, items) (count--, items++, *(items-1))
#define zstreq(a, b) (strcmp(a, b) == 0)

typedef struct {
  char *items;
  size_t len;
  size_t cap;
} String_Builder;

#define SB_fIO_Fmt "%.*s"
#define SB_fIO_Arg(sb) (int)sb->len, sb->items

size_t sb_reserve(String_Builder *sb, size_t amt) {
  if (sb->cap >= amt) return sb->cap;
  size_t ncap = sb->cap == 0 ? 64 : sb->cap;
  while (ncap < amt) ncap = ncap * 2;
  char *ptr = (char*)realloc(sb->items, ncap);
  if (!ptr) return 0;
  sb->items = ptr;
  sb->cap = ncap;
  return ncap;
}
#define sb_append(sb, Char) (sb_reserve(sb, sb->len+1), sb->items[sb->len++] = Char, sb->len)
#define sb_append_buf(sb, pBuf, bLen) (sb_reserve(sb, (sb)->len + bLen), memcpy((sb)->items+(sb)->len, pBuf, bLen), (sb)->len+=bLen)
#define sb_append_zstr(sb, zstr) sb_append_buf(sb, zstr, strlen(zstr))
#define sb_append_null(sb) sb_append(sb, 0)
#define sb_clear(sb) sb->len = 0
#define sb_free(sb) if (sb->items) (free(sb->items), sb->items = (void*)(sb->len = sb->cap = 0))

bool cmd(String_Builder *cmdl_sb) {
  sb_append_null(cmdl_sb);
  const char *cmdl = cmdl_sb->items;
  printf("[CMD] %s\n", cmdl);
  int result = system(cmdl);
  if (result == 1) printf("[INFO] Command failed with exit code: %d\n", result);
  sb_clear(cmdl_sb);
  return result == 0;
}

int main(int argc, char **argv) {
  char *program_name = shift(argc, argv);
  bool build_example = false;
  bool build_obj = false;
  bool with_debug = false;
  String_Builder sb = {0};
  
  while (argc > 0) {
    char *arg = shift(argc, argv);
    if (zstreq(arg, "example")) {
      build_example = true;
      continue;
    }
    if (zstreq(arg, "obj")) {
      build_obj = true;
      continue;
    }
    if (zstreq(arg, "-g")) {
      with_debug = true;
      continue;
    }
    fprintf(stderr, "Unknown argument: `%s`\n", arg);
    printf("Usage: %s (example | obj)\n", program_name);
    return 1;
  }

  if (!build_obj && !build_example) {
    printf("[INFO] No item given to build\n");
    printf("Usage: %s (example | obj)\n", program_name);
    return 0;
  }

  if (build_obj) {
    sb_append_zstr(&sb, "cc -o build/ansi_term.o -c ./ansi_term.h");
    if (with_debug) sb_append_zstr(&sb, " -ggdb");
    sb_append_zstr(&sb, " -DANSI_TERM_IMPLEMENTATION");
    if (!cmd(&sb)) return 1;
  }

  if (build_example) {
    sb_append_zstr(&sb, "cc -o build/example ./example/example.c -I.");
    if (with_debug) sb_append_zstr(&sb, " -ggdb");
    sb_append_zstr(&sb, " -Wall -Wextra -fsanitize=address,undefined");
    if (!cmd(&sb)) return 1;
  }
  
  return 0;
}
