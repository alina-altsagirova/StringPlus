#include "scanf_parser.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "../s21_string.h"

static int parse_whitespace(const char **p, token_t *token);
static int parse_literal(const char **p, token_t *token);
static int parse_conversion(const char **p, token_t *token);
static int parse_scanset(const char **p, token_t *token);
static length_t parse_length_modifier(const char **p);
static int ensure_capacity(token_t **tokens, size_t *capacity, size_t count);

static token_t parse_simple_conversion_token(bool is_suppress, size_t width,
                                             length_t length, char spec) {
  return (token_t){.type = TOK_CONV,
                   .lit = s21_null,
                   .lit_len = 0,
                   .is_suppress = is_suppress,
                   .width = width,
                   .length = length,
                   .spec = spec,
                   .scanset_table = {0},
                   .is_scanset_invert = false};
}
static token_t parse_literal_percent_token(const char **p) {
  const char *literal_start = *p - 1;
  (*p)++;

  return (token_t){.type = TOK_LITERAL,
                   .lit = literal_start,
                   .lit_len = 1,
                   .is_suppress = false,
                   .width = 0,
                   .length = LEN_NONE,
                   .spec = 0,
                   .scanset_table = {0},
                   .is_scanset_invert = false};
}

static int ensure_capacity(token_t **tokens, size_t *capacity, size_t count) {
  int result = 0;
  if (count >= *capacity) {
    *capacity *= 2;
    token_t *new_tokens = realloc(*tokens, *capacity * sizeof(token_t));
    if (!new_tokens) {
      free(*tokens);
      result = -1;
    }
    *tokens = new_tokens;
  }
  return result;
}

static int parse_whitespace(const char **p, token_t *token) {
  while (isspace(**p)) {
    (*p)++;
  }
  *token = (token_t){.type = TOK_WS,
                     .lit = s21_null,
                     .lit_len = 0,
                     .is_suppress = false,
                     .width = 0,
                     .length = LEN_NONE,
                     .spec = 0,
                     .scanset_table = {0},
                     .is_scanset_invert = false};
  return 0;
}

static int parse_literal(const char **p, token_t *token) {
  const char *start = *p;
  while (**p && !isspace(**p) && **p != '%') {
    (*p)++;
  }
  size_t lit_len = *p - start;
  *token = (token_t){.type = TOK_LITERAL,
                     .lit = start,
                     .lit_len = lit_len,
                     .is_suppress = false,
                     .width = 0,
                     .length = LEN_NONE,
                     .spec = 0,
                     .scanset_table = {0},
                     .is_scanset_invert = false};
  return 0;
}

static length_t parse_length_modifier(const char **p) {
  length_t result = LEN_NONE;
  if (s21_strncmp(*p, "hh", 2) == 0) {
    *p += 2;
    result = LEN_HH;
  } else if (s21_strncmp(*p, "ll", 2) == 0) {
    *p += 2;
    result = LEN_LL;
  } else if (**p == 'h') {
    (*p)++;
    result = LEN_H;
  } else if (**p == 'l') {
    (*p)++;
    result = LEN_L;
  } else if (**p == 'L') {
    (*p)++;
    result = LEN_CAP_L;
  }
  return result;
}

static int parse_scanset(const char **p, token_t *token) {
  int result = 0;
  bool is_invert = false;
  unsigned char temp_scanset_table[256];
  s21_memset(temp_scanset_table, 0, sizeof(temp_scanset_table));
  if (**p == '^') {
    is_invert = true;
    (*p)++;
  }
  const char *start_ptr = *p;
  const char *current_ptr = start_ptr;
  bool is_first_char_in_set = true;
  while (*current_ptr && *current_ptr != ']') {
    current_ptr++;
    is_first_char_in_set = false;
  }
  bool is_do = true;
  if (is_do && *current_ptr != ']') result = -5;
  if (is_do && *current_ptr != ']') is_do = false;
  current_ptr = start_ptr;
  is_first_char_in_set = true;
  while (is_do && *current_ptr && *current_ptr != ']') {
    if (*current_ptr == '-' && !is_first_char_in_set && *(current_ptr + 1) &&
        *(current_ptr + 1) != ']') {
      unsigned char start_char = *(current_ptr - 1);
      unsigned char end_char = *(current_ptr + 1);
      for (unsigned char c = start_char;
           start_char <= end_char && c <= end_char; c++) {
        temp_scanset_table[c] = 1;
      }
      current_ptr += 2;
    } else {
      temp_scanset_table[(unsigned char)*current_ptr] = 1;
      current_ptr++;
    }
    is_first_char_in_set = false;
  }
  (*p)++;
  *token = (token_t){.type = TOK_CONV,
                     .lit = s21_null,
                     .lit_len = 0,
                     .is_suppress = false,
                     .width = 0,
                     .length = LEN_NONE,
                     .spec = '[',
                     .scanset_table = {0},
                     .is_scanset_invert = is_invert};
  s21_memcpy(token->scanset_table, temp_scanset_table, 256);
  return result;
}

static int parse_conversion(const char **p, token_t *token) {
  int result = 0;
  if (**p == '\0') {
    result = -2;
  }
  if (**p == '%' && result == 0) {
    *token = parse_literal_percent_token(p);
  }

  bool is_suppress = false;
  if (**p == '*' && result == 0) {
    is_suppress = true;
    (*p)++;
  }

  size_t width = 0;
  while (isdigit(**p)) {
    if (width > SIZE_MAX / 10) {
      result = -3;
    }
    width = width * 10 + (**p - '0');
    (*p)++;
  }

  length_t length = LEN_NONE;
  if (result == 0) {
    length = parse_length_modifier(p);
  }

  if (**p == '\0' && result == 0) {
    result = -4;
  }
  if (result == 0 && **p == '\0') {
    result = -4;
  }

  if (result == 0) {
    char spec = **p;
    (*p)++;

    if (spec == '[') {
      result = parse_scanset(p, token);
      if (result == 0) {
        token->is_suppress = is_suppress;
        token->width = width;
        token->length = length;
      }
    } else {
      *token = parse_simple_conversion_token(is_suppress, width, length, spec);
    }
  }
  return result;
}

int parse_format(const char *fmt, token_t **tokens_out, size_t *ntokens_out) {
  bool is_do = true;
  bool is_loop_do = true;
  size_t count = 0;
  const char *p = fmt;
  size_t capacity = 10;
  token_t *tokens = malloc(capacity * sizeof(token_t));
  int result = 0;
  while (is_do && is_loop_do && *p && result == 0) {
    if (ensure_capacity(&tokens, &capacity, count) != 0) {
      free(tokens);
      result = -1;
      is_loop_do = false;
    }
    token_t token;
    if (is_do && isspace(*p)) {
      result = parse_whitespace(&p, &token);
    } else if (is_do && *p == '%') {
      p++;
      result = parse_conversion(&p, &token);
    } else if (is_do) {
      result = parse_literal(&p, &token);
    }
    if (is_do && result != 0) {
      free(tokens);
      *tokens_out = s21_null;
      *ntokens_out = 0;
      is_do = false;
    } else if (is_do) {
      tokens[count++] = token;
    }
  }
  if (is_do) *tokens_out = tokens;
  if (is_do) *ntokens_out = count;
  return result;
}

void free_format_tokens(token_t *tokens, size_t ntokens) {
  (void)ntokens;
  if (tokens) {
    free(tokens);
  }
}
