#ifndef SCANF_PARSER_H
#define SCANF_PARSER_H

#include <stdbool.h>
#include <stddef.h>

typedef enum { TOK_LITERAL, TOK_WS, TOK_CONV } token_type_t;
typedef enum { LEN_NONE, LEN_HH, LEN_H, LEN_L, LEN_LL, LEN_CAP_L } length_t;
typedef struct {
  token_type_t type;
  const char *lit;
  size_t lit_len;
  bool is_suppress;
  size_t width;
  length_t length;
  char spec;
  unsigned char scanset_table[256];
  bool is_scanset_invert;
} token_t;

int parse_format(const char *fmt, token_t **tokens_out, size_t *ntokens_out);
void free_format_tokens(token_t *tokens, size_t ntokens);

#endif