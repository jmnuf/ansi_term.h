#ifndef _ANSI_TERM_H
#define _ANSI_TERM_H

#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#include "ansi_term_string.h"

#ifndef ANSI_TERM_READ_BUFFER_SIZE
#  define ANSI_TERM_READ_BUFFER_SIZE 1024
#endif // ANSI_TERM_READ_BUFFER_SIZE

#define ANSI_TERM_MOVE_CURSOR_TO_LINE_START  "\r"
#define ANSI_TERM_MOVE_CURSOR_TO_HOME        "\x1b[H"

#define ANSI_TERM_SAVE_CURSOR_POSITION     "\x1b[s"
#define ANSI_TERM_RESTORE_CURSOR_POSITION  "\x1b[u"

#define ANSI_TERM_CLEAR_FROM_CURSOR_TO_LINE_END    "\x1b[0K"
#define ANSI_TERM_CLEAR_FROM_CURSOR_TO_LINE_START  "\x1b[1K"
#define ANSI_TERM_CLEAR_CURSOR_CURRENT_LINE        "\x1b[2K"

#define ANSI_TERM_CLEAR_FROM_CURSOR_TO_SCREEN_END    "\x1b[0J"
#define ANSI_TERM_CLEAR_FROM_CURSOR_TO_SCREEN_START  "\x1b[1J"
#define ANSI_TERM_CLEAR_ENTIRE_SCREEN                "\x1b[2J"


void ansi_term_enable_alt_buffer();
void ansi_term_disable_alt_buffer();

typedef struct {
  size_t cols;
  size_t rows;
} Ansi_Term_Window;

bool ansi_term_window_size(Ansi_Term_Window *w);

typedef enum {
  ANSI_TERM_COLORING_TAG_NONE,
  ANSI_TERM_COLORING_TAG_RGB,
  ANSI_TERM_COLORING_TAG_CODE,
  ANSI_TERM_COLORING_TAG_DEFAULT,
} Ansi_Term_Coloring_Tag;

typedef struct {
  Ansi_Term_Coloring_Tag tag;
  unsigned char r, g, b;
} Ansi_Term_Coloring_Rgb;

typedef struct {
  Ansi_Term_Coloring_Tag tag;
  unsigned char id;
} Ansi_Term_Coloring_Code;

typedef union {
  Ansi_Term_Coloring_Tag tag;
  Ansi_Term_Coloring_Rgb rgb;
  Ansi_Term_Coloring_Code existing;
} Ansi_Term_Coloring;

typedef struct {
  Ansi_Term_Coloring coloring;
  bool italic;
  bool bold;
  bool underlined;
  bool dimmed;
  bool striked;
} Ansi_Term_Foreground;

typedef struct {
  Ansi_Term_Coloring coloring;
} Ansi_Term_Background;

#define ANSI_TERM_FG_COLORING_BLACK    ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 30 })
#define ANSI_TERM_FG_COLORING_RED      ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 31 })
#define ANSI_TERM_FG_COLORING_GREEN    ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 32 })
#define ANSI_TERM_FG_COLORING_YELLOW   ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 33 })
#define ANSI_TERM_FG_COLORING_BLUE     ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 34 })
#define ANSI_TERM_FG_COLORING_MAGENTA  ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 35 })
#define ANSI_TERM_FG_COLORING_CYAN     ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 36 })
#define ANSI_TERM_FG_COLORING_WHITE    ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 37 })

#define ANSI_TERM_BG_COLORING_BLACK    ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 40 })
#define ANSI_TERM_BG_COLORING_RED      ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 41 })
#define ANSI_TERM_BG_COLORING_GREEN    ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 42 })
#define ANSI_TERM_BG_COLORING_YELLOW   ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 43 })
#define ANSI_TERM_BG_COLORING_BLUE     ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 44 })
#define ANSI_TERM_BG_COLORING_MAGENTA  ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 45 })
#define ANSI_TERM_BG_COLORING_CYAN     ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 46 })
#define ANSI_TERM_BG_COLORING_WHITE    ((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_CODE, .id = 47 })

#define ANSI_TERM_COLORING_DEFAULT       ((Ansi_Term_Coloring)((Ansi_Term_Coloring_Code) { .tag = ANSI_TERM_COLORING_TAG_DEFAULT }))
#define ANSI_TERM_COLORING_RGB(R, G, B)  ((Ansi_Term_Coloring_Rgb)  { .tag = ANSI_TERM_COLORING_TAG_RGB, .r = R, .g = G, .b = B })

typedef struct {
  Ansi_Term_Foreground fg;
  Ansi_Term_Background bg;
} Ansi_Term_Styles;

void ansi_term_set_fg_style(Ansi_Term_Foreground styles);
void ansi_term_set_fg_color(Ansi_Term_Coloring coloring);
void ansi_term_set_bg_color(Ansi_Term_Coloring coloring);
void ansi_term_set_styles(Ansi_Term_Styles styles);

void ansi_term_clear_from_cursor_to_screen_end();
void ansi_term_clear_screen();

void ansi_term_printfn(const char *fmt, ...);
void ansi_term_printn(const char *message);


void ansi_term_save_cursor_position();
void ansi_term_restore_cursor_position();

void ansi_term_move_cursor_home();
void ansi_term_move_cursor_x_by(int cols_count);
void ansi_term_move_cursor_y_by(int rows_count);
void ansi_term_move_cursor_by(int x, int y);

bool ansi_term_read(Ansi_Term_String *read_data);
bool ansi_term_read_line(Ansi_Term_String_Builder *read_data);

#endif // _ANSI_TERM_H




#ifdef ANSI_TERM_IMPLEMENTATION

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/ioctl.h>

#define ANSI_TERM_STR_IMPLEMENTATION
#include "ansi_term_string.h"

static bool ansi_term_alt_buffer_enabled = false;

void ansi_term_enable_alt_buffer() {
  ansi_term_alt_buffer_enabled = true;
  printf("\x1b[?1049h" ANSI_TERM_CLEAR_ENTIRE_SCREEN ANSI_TERM_MOVE_CURSOR_TO_HOME);
  fflush(stdout);
}

void ansi_term_disable_alt_buffer() {
  ansi_term_alt_buffer_enabled = false;
  printf("\x1b[?1049l");
  fflush(stdout);
}


void ansi_term_set_fg_style(Ansi_Term_Foreground styles) {
  printf("\x1b[");
  if (styles.dimmed) {
    printf("2m");
  } else {
    printf("22m");
  }

  printf("\x1b[");
  if (styles.italic) {
    printf("3m");
  } else {
    printf("23m");
  }

  printf("\x1b[");
  if (styles.bold) {
    printf("1m");
  } else {
    printf("22m");
  }

  printf("\x1b[");
  if (styles.underlined) {
    printf("4m");
  } else {
    printf("24m");
  }

  printf("\x1b[");
  if (styles.striked) {
    printf("9m");
  } else {
    printf("29m");
  }

  ansi_term_set_fg_color(styles.coloring);
}

void ansi_term_set_fg_color(Ansi_Term_Coloring coloring) {
  switch (coloring.tag) {
  case ANSI_TERM_COLORING_TAG_NONE:
    break;

  case ANSI_TERM_COLORING_TAG_CODE:
    printf("\x1b[%dm", coloring.existing.id);
    break;

  case ANSI_TERM_COLORING_TAG_RGB:
    printf("\x1b[38;2;%u;%u;%dm", coloring.rgb.r, coloring.rgb.g, coloring.rgb.b);
    break;

  case ANSI_TERM_COLORING_TAG_DEFAULT:
    printf("\x1b[39m");
    break;
  }
}

void ansi_term_set_bg_color(Ansi_Term_Coloring coloring) {
  switch (coloring.tag) {
  case ANSI_TERM_COLORING_TAG_NONE:
    break;

  case ANSI_TERM_COLORING_TAG_CODE:
    printf("\x1b[%dm", coloring.existing.id);
    break;

  case ANSI_TERM_COLORING_TAG_RGB:
    printf("\x1b[48;2;%u;%u;%dm", coloring.rgb.r, coloring.rgb.g, coloring.rgb.b);
    break;

  case ANSI_TERM_COLORING_TAG_DEFAULT:
    printf("\x1b[49m");
    break;
  }
}

void ansi_term_set_styles(Ansi_Term_Styles styles) {
  ansi_term_set_bg_color(styles.bg.coloring);
  ansi_term_set_fg_style(styles.fg);
}


void ansi_term_clear_screen() {
  printf(ANSI_TERM_CLEAR_ENTIRE_SCREEN ANSI_TERM_MOVE_CURSOR_TO_HOME);
}

void ansi_term_clear_from_cursor_to_screen_end() {
  printf(ANSI_TERM_CLEAR_FROM_CURSOR_TO_SCREEN_END);
}

void ansi_term_printfn(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  vfprintf(stdout, fmt, args);
  va_end(args);
  if (ansi_term_alt_buffer_enabled) {
    printf("\x1b[1E");
  } else {
    printf("\n");
  }
}

void ansi_term_printn(const char *message) {
  if (ansi_term_alt_buffer_enabled) {
    printf("%s\x1b[1E", message);
  } else {
    printf("%s\n", message);
  }
}

bool ansi_term_window_size(Ansi_Term_Window *w) {
  struct winsize ws;
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) < 0) {
    fprintf(stderr, "[ERROR] Failed to read window size: %s\n", strerror(errno));
    return false;
  }

  w->cols = ws.ws_col;
  w->rows = ws.ws_row;

  return true;
}

void ansi_term_move_cursor_home() {
  printf("\x1b[H");
}

void ansi_term_save_cursor_position() {
  printf("\x1b[s");
}
void ansi_term_restore_cursor_position() {
  printf("\x1b[u");
}

void ansi_term_move_cursor_y_by(int rows_count) {
  if (rows_count == 0) return;
  char code = 'B';
  if (rows_count < 0) {
    code = 'A';
    rows_count *= -1;
  }
  printf("\x1b[%d%c", (int)rows_count, code);
}

void ansi_term_move_cursor_x_by(int cols_count) {
  if (cols_count == 0) return;
  char code = 'C';
  if (cols_count < 0) {
    code = 'D';
    cols_count *= -1;
  }
  printf("\x1b[%d%c", (int)cols_count, code);
}

void ansi_term_move_cursor_by(int x, int y) {
  ansi_term_move_cursor_x_by(x);
  ansi_term_move_cursor_y_by(y);
}

bool ansi_term_read(Ansi_Term_String *read_data) {
  static char buf[ANSI_TERM_READ_BUFFER_SIZE];
  errno = 0;
  int n = read(STDIN_FILENO, buf, ANSI_TERM_READ_BUFFER_SIZE);

  if (n < 0) {
    perror("[ERROR] read failure");
    return false;
  }

  if (read_data) *read_data = ansi_term_str_trim((Ansi_Term_String) { .data = buf, .len = n });

  return true;
}

bool ansi_term_read_line(Ansi_Term_String_Builder *read_data) {
  if (read_data) {
    bool is_initialized = true;
    if (read_data->items == NULL) {
      is_initialized = false;
      read_data->cap = 0;
      read_data->len = 0;
    }
    errno = 0;
    ssize_t n = getline(&read_data->items, &read_data->cap, stdin);

    if (n < 0) {
      if (!is_initialized) {
	if (read_data->items) free((void*)read_data->items);
	read_data->items = NULL;
	read_data->len = 0;
	read_data->cap = 0;
      }
      perror("[ERROR] getline failed");
      return false;
    }

    while (n > 0 && ansi_term_str_char_is_space(read_data->items[n-1])) {
      n -= 1;
    }
    read_data->len = n;

    return true;
  }

  char *line = NULL;
  size_t cap = 0;
  errno = 0;
  getline(&line, &cap, stdin);
  if (line) free(line);

  if (errno != 0) {
    perror("[ERROR] getline failed");
    return false;
  }

  return true;
}

#endif // ANSI_TERM_IMPLEMENTATION
