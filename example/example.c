#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <string.h>

#include "lists.h"
#include "ansi_term.h"

#define flush() fflush(stdout)

#define SAFE_FREE(ptr) if (ptr) (free(ptr), ptr = NULL)

#define String Ansi_Term_String
#define String_Builder Ansi_Term_String_Builder

#define str_eq ansi_term_str_eq
#define str_trim ansi_term_str_trim
#define str_from_zstr(zStr) ansi_term_str_from_zstr(zStr)

#define SAVE_STACK_CAPACITY 5

typedef struct {
  String sv;
  bool saved;
  bool error;
} History_Line;

typedef struct {
  String_Builder buffer;
  History_Line *items;
  size_t len;
  size_t cap;
} History;

typedef struct {
  Ansi_Term_Window window;
  History history;
} Global_Context;

Global_Context ctx = {0};

void draw_window_frame() {
  ansi_term_clear_screen();

  printf("╔");
  for (size_t i = 0; i < ctx.window.cols - 2; ++i) printf("═");
  printf("╗");

  ansi_term_move_cursor_home();
  ansi_term_move_cursor_y_by(1);
  for (size_t i = 0; i < ctx.window.rows - 2; ++i) {
    printf("║");
    ansi_term_move_cursor_by(-1, 1);
  }

  ansi_term_move_cursor_home();
  ansi_term_move_cursor_by(ctx.window.cols, 1);
  for (size_t i = 0; i < ctx.window.rows; ++i) {
    printf("║");
    ansi_term_move_cursor_y_by(1);
  }
  ansi_term_move_cursor_x_by(-ctx.window.cols);
  printf("╚");
  for (size_t i = 0; i < ctx.window.cols - 2; ++i) printf("═");
  printf("╝");

  ansi_term_move_cursor_home();
  ansi_term_move_cursor_y_by(1);

  if (ctx.history.len) {
    size_t width = ctx.window.cols - 5;
    size_t rows  = ctx.window.rows > 3 ? ctx.window.rows - 3 : 3;
    rows  = ctx.history.len < rows ? ctx.history.len : rows;
    size_t idx   = ctx.history.len > rows ? ctx.history.len - rows : 0;
    // size_t last  = idx + rows > ctx.history.len ? ctx.history.len : idx + rows;
    lists_foreach_offset(History_Line, it, &ctx.history, idx) {
      String sv = it->sv;
      if (sv.len < width) {
	ansi_term_printfn("╟─%s "Ansi_Term_Str_Fmt"\r", it->saved ? "◇" : "┤", Ansi_Term_Str_Arg(sv));
      } else {
	size_t len = width - 5;
	ansi_term_printfn("╟─%s "Ansi_Term_Str_Fmt"...\r", it->saved ? "◇" : "┤", len, sv.data);
      }
    }
  }

  printf("╟─◈ ");
  flush();
}


void handle_command(String cmd, bool *should_quit) {
  if (str_eq(cmd, str_from_zstr("q")) || str_eq(cmd, str_from_zstr("quit")) || str_eq(cmd, str_from_zstr("exit"))) {
    *should_quit = true;
    return;
  }

  if (str_eq(cmd, str_from_zstr("save"))) {
    if (ctx.history.len > 0) {
      size_t i = ctx.history.len - 1;
      while (true) {
	if (!ctx.history.items[i].error) {
	  ctx.history.items[i].saved = true;
	  break;
	}
	if (i == 0) break;
	i--;
      }
    }
    return;
  }

  if (str_eq(cmd, str_from_zstr("restore"))) {
    while (ctx.history.len > 0) {
      History_Line *item = lists_try_last(&ctx.history);
      if (!item) break;

      if (item->saved) {
	item->saved = false;
	return;
      }

      ctx.history.buffer.len -= item->sv.len;
      ctx.history.len--;
    }
    return;
  }

  
  History_Line *hline = lists_try_last(&ctx.history);
  size_t index;
  if (hline != NULL && hline->error) {
    ctx.history.buffer.len -= hline->sv.len;
    index = ctx.history.buffer.len - 1;
  } else {
    index = ctx.history.buffer.len;
    lists_push(&ctx.history, ((History_Line){0}));
    hline = lists_try_last(&ctx.history);
  }
  ansi_term_sb_appendf(&ctx.history.buffer, "[ERROR] Unknown command: '"Ansi_Term_Str_Fmt"'", Ansi_Term_Str_Arg(cmd));
  String sv = { .data = ctx.history.buffer.items + index, .len = ctx.history.buffer.len - index };
  *hline = (History_Line) { .sv = sv, .error = true, };
}


int main(void) {
  ansi_term_enable_alt_buffer();
  Ansi_Term_Styles styles = {0};
  styles.fg.coloring = ANSI_TERM_COLORING_DEFAULT;
  styles.bg.coloring = ANSI_TERM_COLORING_DEFAULT;
  ansi_term_set_styles(styles);

  String_Builder input = {0};
  String_Builder *buffer = &ctx.history.buffer;


  bool should_quit = false;
  while (!should_quit) {
    ansi_term_sb_free(&input);
    ansi_term_window_size(&ctx.window);

    draw_window_frame();

    if (!ansi_term_read_line(&input)) {
      sleep(5);
      ansi_term_disable_alt_buffer();
      return 1;
    }

    String line = ansi_term_str_trim(ansi_term_str_from_sb(&input));
    if (line.len == 0) {
      // ansi_term_disable_alt_buffer();
      // return 69;
      continue;
    }

    if (line.data[0] == ':') {
      handle_command((String) { .data = line.data + 1, .len = line.len - 1 }, &should_quit);
      continue;
    }

    History_Line *last = lists_try_last(&ctx.history);
    size_t index = buffer->len;
    if (last && last->error) {
      last->error = false;
      index -= last->sv.len;
      buffer->len -= last->sv.len;
    }
    ansi_term_sb_append_str(buffer, line);
    String sv = (String) { .data = buffer->items + index, .len = line.len };
    History_Line item = { .sv = sv };

    lists_push(&ctx.history, item);
  }

  ansi_term_disable_alt_buffer();
  ansi_term_sb_free(&input);
  ansi_term_sb_free(buffer);

  return 0;
}

#define ANSI_TERM_IMPLEMENTATION
#include "ansi_term.h"
