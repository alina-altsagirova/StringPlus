#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>

#include "../s21_string.h"
#include "../utils/conversions.h"
#include "../utils/in_mem.h"
#include "../utils/scanf_parser.h"

static int sscanf_source(const char *str, const char *format, va_list *args);

static int sscanf_source(const char *str, const char *format, va_list *args) {
  in_mem_t in;
  token_t *tokens = s21_null;
  s21_size_t tokens_count = 0;
  int assigned = 0;
  bool is_do = true;
  bool is_loop_do = true;
  int parse_result = parse_format(format, &tokens, &tokens_count);
  if (parse_result != 0) is_do = false;

  if (is_do) in_mem_init(&in, str);
  if (is_do && (in_mem_peek(&in, 0) == -1 || in_mem_peek(&in, 0) == '\0')) {
    is_do = false;
    assigned = -1;
  }

  for (s21_size_t i = 0; is_do && i < tokens_count && is_loop_do; ++i) {
    int ch;
    bool is_nested_loop_do = true;
    const token_t *t = &tokens[i];
    while (t->type == TOK_WS && (ch = in_mem_peek(&in, 0)) != -1 && isspace(ch))
      in_mem_advance(&in, 1);
    for (s21_size_t j = 0;
         is_nested_loop_do && t->type == TOK_LITERAL && j < t->lit_len; ++j) {
      int ch = in_mem_peek(&in, j);
      if (ch == -1 || (char)ch != t->lit[j]) is_loop_do = false;
      if (ch == -1 || (char)ch != t->lit[j]) is_nested_loop_do = false;
    }
    if (t->type == TOK_LITERAL && is_loop_do) in_mem_advance(&in, t->lit_len);
    if (t->type == TOK_CONV) {
      int conv_res = process_conversion(t, &in, args, &assigned);
      if (conv_res <= 0) is_loop_do = false;
    }
  }
  free_format_tokens(tokens, tokens_count);
  return assigned;
}

int s21_sscanf(const char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);
  int result = sscanf_source(str, format, &args);
  va_end(args);
  return result;
}
