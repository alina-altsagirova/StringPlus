#include "conversions.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>

#include "../s21_string.h"
#include "in_mem.h"

typedef enum { O, U } multiple_ou_t;
typedef enum { I, X, P } multiple_ixp_t;
typedef enum { F, E, G } multiple_feg_t;
typedef enum { S, C, SET } multiple_scset_t;

static bool is_digit(int ch);
static bool is_oct(int ch);
static bool is_hex_nox(int ch);
static bool is_float(int ch);
static bool is_hex(int ch);
static void extend_buffer(bool *is_do, int *result, char *buf,
                          s21_size_t *buf_capacity, s21_size_t *read_count);
static int handle_n(const token_t *token, in_mem_t *in, va_list *args);

static void store_signed(long long value, length_t length, va_list *args,
                         int *assigned);
static void store_unsigned(unsigned long long value, length_t length,
                           va_list *args, int *assigned);
static void store_float(long double value, length_t length, va_list *args,
                        int *assigned);
static void store_pointer(unsigned long long value, va_list *args,
                          int *assigned);
static int handle_multiple_feg(const token_t *token, in_mem_t *in,
                               va_list *args, int *assigned);
static int handle_multiple_ou(const token_t *token, in_mem_t *in, va_list *args,
                              int *assigned, const multiple_ou_t type);
static int handle_multiple_ixp(const token_t *token, in_mem_t *in,
                               va_list *args, int *assigned,
                               const multiple_ixp_t type);
static int handle_multiple_scset(const token_t *token, in_mem_t *in,
                                 va_list *args, int *assigned,
                                 multiple_scset_t type);
static int handle_scanset(const token_t *token, in_mem_t *in, va_list *args,
                          int *assigned);
static int handle_s(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_d(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_c(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_i(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_x(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_p(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_o(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_u(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_f(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_e(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);
static int handle_g(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned);

static bool is_digit(int ch) { return ch >= '0' && ch <= '9'; }
static bool is_oct(int ch) { return ch >= '0' && ch <= '7'; }
static bool is_hex_nox(int ch) {
  return (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') ||
         (ch >= 'A' && ch <= 'F');
}
static bool is_float(int ch) {
  return isdigit(ch) || ch == '+' || ch == '-' || ch == '.' || ch == 'e' ||
         ch == 'E' || isalpha(ch);
}
static bool is_hex(int ch) {
  return (is_hex_nox(ch) || ch == 'x' || ch == 'X');
}

static void extend_buffer(bool *is_do, int *result, char *buf,
                          s21_size_t *buf_capacity, s21_size_t *read_count) {
  *buf_capacity *= 2;
  char *tmp = calloc(*buf_capacity + 1, sizeof(char));
  if (!tmp) *is_do = false;
  if (!tmp) *result = -1;
  if (tmp) s21_memcpy(tmp, buf, *read_count);
  if (is_do && buf) free(buf);
  if (is_do) buf = tmp;
}

static void store_signed(long long value, length_t length, va_list *args,
                         int *assigned) {
  if (length == LEN_LL) {
    long long *dest = va_arg(*args, long long *);
    if (dest) *dest = value;
  } else if (length == LEN_L) {
    long *dest = va_arg(*args, long *);
    if (dest) *dest = (long)value;
  } else if (length == LEN_H) {
    short *dest = va_arg(*args, short *);
    if (dest) *dest = (short)value;
  } else if (length == LEN_HH) {
    signed char *dest = va_arg(*args, signed char *);
    if (dest) *dest = (signed char)value;
  } else {
    int *dest = va_arg(*args, int *);
    if (dest) *dest = (int)value;
  }
  (*assigned)++;
}

static void store_unsigned(unsigned long long value, length_t length,
                           va_list *args, int *assigned) {
  if (length == LEN_LL) {
    unsigned long long *dest = va_arg(*args, unsigned long long *);
    if (dest) *dest = value;
  } else if (length == LEN_L) {
    unsigned long *dest = va_arg(*args, unsigned long *);
    if (dest) *dest = (unsigned long)value;
  } else if (length == LEN_H) {
    unsigned short *dest = va_arg(*args, unsigned short *);
    if (dest) *dest = (unsigned short)value;
  } else if (length == LEN_HH) {
    unsigned char *dest = va_arg(*args, unsigned char *);
    if (dest) *dest = (unsigned char)value;
  } else {
    unsigned int *dest = va_arg(*args, unsigned int *);
    if (dest) *dest = (unsigned int)value;
  }
  (*assigned)++;
}

static void store_float(long double value, length_t length, va_list *args,
                        int *assigned) {
  if (length == LEN_CAP_L) {
    long double *dest = va_arg(*args, long double *);
    if (dest) *dest = value;
  } else if (length == LEN_L) {
    double *dest = va_arg(*args, double *);
    if (dest) *dest = (double)value;
  } else {
    float *dest = va_arg(*args, float *);
    if (dest) *dest = (float)value;
  }
  (*assigned)++;
}

static void store_pointer(unsigned long long value, va_list *args,
                          int *assigned) {
  void **pp = va_arg(*args, void **);
  if (pp) *pp = (void *)(uintptr_t)value;
  (*assigned)++;
}

static int handle_n(const token_t *token, in_mem_t *in, va_list *args) {
  s21_size_t total = in_mem_get_read_count(in);
  s21_size_t skipped = 0;
  int ch;
  while ((ch = in_mem_peek(in, skipped)) != -1 && isspace(ch)) skipped++;
  total += skipped;

  if (!token->is_suppress) {
    if (token->length == LEN_NONE) {
      int *p = va_arg(*args, int *);
      if (p) *p = (int)total;
    } else if (token->length == LEN_HH) {
      signed char *p = va_arg(*args, signed char *);
      if (p) *p = (signed char)total;
    } else if (token->length == LEN_H) {
      short *p = va_arg(*args, short *);
      if (p) *p = (short)total;
    } else if (token->length == LEN_L) {
      long *p = va_arg(*args, long *);
      if (p) *p = (long)total;
    } else if (token->length == LEN_LL) {
      long long *p = va_arg(*args, long long *);
      if (p) *p = (long long)total;
    }
  }
  return 0;
}

static int handle_multiple_feg(const token_t *token, in_mem_t *in,
                               va_list *args, int *assigned) {
  int result = 1;
  bool is_do = true;
  bool is_loop_do = true;
  s21_size_t skipped = 0;
  s21_size_t read_count = 0;
  s21_size_t buf_capacity = token->width ? token->width : 255;
  char *buf = calloc(buf_capacity + 1, sizeof(char));
  char *num_end = s21_null;
  double num;
  long double lnum;
  int ch;
  while ((ch = in_mem_peek(in, skipped)) != -1 && isspace(ch)) skipped++;
  while (is_loop_do && (ch = in_mem_peek(in, skipped + read_count)) != -1 &&
         !isspace(ch)) {
    bool is_next_loop = false;
    if (token->width != 0 && read_count >= token->width) is_loop_do = false;
    if (((char)ch == '+' || (char)ch == '-') && read_count == 0) {
      buf[read_count] = (char)ch;
      is_next_loop = true;
      read_count++;
    }
    if (!is_next_loop && !is_float(ch)) is_loop_do = false;
    if (!is_next_loop && is_loop_do && read_count >= buf_capacity)
      extend_buffer(&is_do, &result, buf, &buf_capacity, &read_count);
    if (!is_next_loop && is_loop_do && is_do) buf[read_count] = (char)ch;
    if (!is_next_loop && is_loop_do && is_do) read_count++;
  }
  const bool is_only_sign =
      (read_count == 1 && (buf[0] == '+' || buf[0] == '-'));
  if (is_do && (!read_count || is_only_sign)) is_do = false;
  if (is_do && (!read_count || is_only_sign)) result = 0;
  if (is_do) buf[read_count] = '\0';
  if (is_do && token->length == LEN_CAP_L) lnum = strtold(buf, &num_end);
  if (is_do && (token->length == LEN_L || token->length == LEN_NONE))
    num = strtod(buf, &num_end);
  if (is_do && num_end == buf) is_do = false;
  if (is_do && num_end == buf) result = 0;
  if (is_do && num_end != buf)
    in_mem_advance(in, skipped + (s21_size_t)(num_end - buf));
  if (is_do && num_end != buf && !token->is_suppress) {
    if (token->length == LEN_CAP_L)
      store_float(lnum, token->length, args, assigned);
    else
      store_float((long double)num, token->length, args, assigned);
  }
  if (buf) free(buf);
  return result;
}

static int handle_multiple_ixp(const token_t *token, in_mem_t *in,
                               va_list *args, int *assigned,
                               const multiple_ixp_t type) {
  int result = 1;
  bool is_do = true;
  bool is_loop_do = true;
  s21_size_t skipped = 0;
  s21_size_t read_count = 0;
  s21_size_t buf_capacity = token->width ? token->width : 255;
  char *buf = calloc(buf_capacity + 1, sizeof(char));
  char *num_end = s21_null;
  long long num;
  unsigned long long unum;
  int ch;
  while (is_do && (ch = in_mem_peek(in, skipped)) != -1 && isspace(ch))
    skipped++;
  if (in_mem_peek(in, 0) == -1) is_do = false;
  if (in_mem_peek(in, 0) == -1) result = -1;
  while (is_do && is_loop_do &&
         (ch = in_mem_peek(in, skipped + read_count)) != -1 && !isspace(ch)) {
    bool is_next_loop = false;
    if (token->width != 0 && read_count >= token->width) is_loop_do = false;
    if ((type == I || type == X) && ((char)ch == '+' || (char)ch == '-') &&
        read_count == 0) {
      buf[read_count] = (char)ch;
      is_next_loop = true;
      read_count++;
    }
    if (!is_next_loop && !is_hex(ch)) is_loop_do = false;
    if (!is_next_loop && is_loop_do && read_count >= buf_capacity)
      extend_buffer(&is_do, &result, buf, &buf_capacity, &read_count);
    if (!is_next_loop && is_loop_do && is_do) buf[read_count] = (char)ch;
    if (!is_next_loop && is_loop_do && is_do) read_count++;
  }
  const bool is_only_sign =
      (read_count == 1 && (buf[0] == '+' || buf[0] == '-'));
  if (is_do && (!read_count || is_only_sign)) is_do = false;
  if (is_do && (!read_count || is_only_sign)) result = 0;
  if (is_do) buf[read_count] = '\0';
  if (is_do && (type == I || type == X))
    num = strtoll(buf, &num_end, type == I ? 0 : 16);
  if (is_do && type == P) unum = strtoull(buf, &num_end, 16);
  if (is_do && num_end == buf) is_do = false;
  if (is_do && num_end == buf) result = 0;
  if (is_do && num_end != buf)
    in_mem_advance(in, skipped + (s21_size_t)(num_end - buf));
  if (is_do && num_end != buf && !token->is_suppress) {
    if (type == I || type == X)
      store_signed(num, token->length, args, assigned);
    if (type == P) store_pointer(unum, args, assigned);
  }
  if (buf) free(buf);
  return result;
}

static int handle_multiple_ou(const token_t *token, in_mem_t *in, va_list *args,
                              int *assigned, const multiple_ou_t type) {
  int result = 1;
  bool is_do = true;
  bool is_loop_do = true;
  s21_size_t skipped = 0;
  s21_size_t read_count = 0;
  s21_size_t buf_capacity = token->width ? token->width : 255;
  char *buf = calloc(buf_capacity + 1, sizeof(char));
  char *num_end = s21_null;
  unsigned long long num;
  int ch;
  while ((ch = in_mem_peek(in, skipped)) != -1 && isspace(ch)) skipped++;
  while (is_loop_do && (ch = in_mem_peek(in, skipped + read_count)) != -1 &&
         !isspace(ch)) {
    bool is_next_loop = false;
    if (token->width != 0 && read_count >= token->width) is_loop_do = false;
    if (((char)ch == '+' || (char)ch == '-') && read_count == 0) {
      buf[read_count] = (char)ch;
      read_count++;
      is_next_loop = true;
    }
    if (!is_next_loop && type == U && !is_digit(ch)) is_loop_do = false;
    if (!is_next_loop && type == O && !is_oct(ch)) is_loop_do = false;
    if (!is_next_loop && is_loop_do && read_count >= buf_capacity)
      extend_buffer(&is_do, &result, buf, &buf_capacity, &read_count);
    if (!is_next_loop && is_loop_do && is_do) buf[read_count] = (char)ch;
    if (!is_next_loop && is_loop_do && is_do) read_count++;
  }
  const bool is_only_sign =
      (read_count == 1 && (buf[0] == '+' || buf[0] == '-'));
  if (is_do && (!read_count || is_only_sign)) is_do = false;
  if (is_do && (!read_count || is_only_sign)) result = 0;
  if (is_do) buf[read_count] = '\0';
  if (is_do && type == U) num = strtoull(buf, &num_end, 10);
  if (is_do && type == O) num = strtoull(buf, &num_end, 8);
  if (is_do && num_end == buf) is_do = false;
  if (is_do && num_end == buf) result = 0;
  if (is_do && num_end != buf)
    in_mem_advance(in, skipped + (s21_size_t)(num_end - buf));
  if (is_do && num_end != buf && !token->is_suppress)
    store_unsigned(num, token->length, args, assigned);
  if (buf) free(buf);
  return result;
}

static int handle_d(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  int result = 1;
  bool is_do = true;
  bool is_loop_do = true;
  s21_size_t skipped = 0;
  s21_size_t read_count = 0;
  s21_size_t buf_capacity = token->width ? token->width : 255;
  char *buf = calloc(buf_capacity + 1, sizeof(char));
  char *num_end = s21_null;
  long long num;
  int ch;
  while ((ch = in_mem_peek(in, skipped)) != -1 && isspace(ch)) skipped++;
  while (is_loop_do && (ch = in_mem_peek(in, skipped + read_count)) != -1 &&
         !isspace(ch)) {
    bool is_next_loop = false;
    if (token->width != 0 && read_count >= token->width) is_loop_do = false;
    if (((char)ch == '+' || (char)ch == '-') && read_count == 0) {
      buf[read_count] = (char)ch;
      read_count++;
      is_next_loop = true;
    }
    if (!is_next_loop && !is_digit(ch)) is_loop_do = false;
    if (!is_next_loop && is_loop_do && read_count >= buf_capacity)
      extend_buffer(&is_do, &result, buf, &buf_capacity, &read_count);
    if (!is_next_loop && is_loop_do && is_do) buf[read_count] = (char)ch;
    if (!is_next_loop && is_loop_do && is_do) read_count++;
  }
  const bool is_only_sign =
      (read_count == 1 && (buf[0] == '+' || buf[0] == '-'));
  if (is_do && (!read_count || is_only_sign)) is_do = false;
  if (is_do && (!read_count || is_only_sign)) result = 0;
  if (is_do) buf[read_count] = '\0';
  if (is_do) num = strtoll(buf, &num_end, 10);
  if (is_do && num_end == buf) is_do = false;
  if (is_do && num_end == buf) result = 0;
  if (is_do && num_end != buf)
    in_mem_advance(in, skipped + (s21_size_t)(num_end - buf));
  if (is_do && num_end != buf && !token->is_suppress)
    store_signed(num, token->length, args, assigned);
  if (buf) free(buf);
  return result;
}

static int handle_percent(in_mem_t *in) {
  int ch = in_mem_peek(in, 0);
  bool is_percent = (ch != -1 && (char)ch == '%');
  if (is_percent) in_mem_advance(in, 1);
  return is_percent ? 1 : 0;
}

static int handle_multiple_scset(const token_t *token, in_mem_t *in,
                                 va_list *args, int *assigned,
                                 multiple_scset_t type) {
  int result = 1;
  bool is_do = true;
  bool is_loop_do = true;
  s21_size_t skipped = 0;
  s21_size_t read_count = 0;
  s21_size_t buf_capacity = token->width ? token->width : (type == C ? 1 : 255);
  char *buf = calloc(buf_capacity + 1, sizeof(char));
  int ch;
  if (!buf) is_do = false;
  if (!buf) result = -1;

  if (type == C) {
    ch = in_mem_peek(in, 0);
    if (ch != -1 && is_do) {
      buf[0] = (char)ch;
      read_count = 1;
      in_mem_advance(in, 1);
    } else {
      result = 0;
      is_do = false;
    }
  } else {
    while ((ch = in_mem_peek(in, skipped)) != -1 && isspace(ch)) skipped++;
    while (is_do && is_loop_do &&
           (ch = in_mem_peek(in, skipped + read_count)) != -1) {
      bool is_valid = true;
      if (type == S && isspace(ch))
        is_valid = false;
      else if (type == SET) {
        unsigned char symbol = (unsigned char)ch;
        bool is_in_set = token->scanset_table[symbol];
        is_valid = token->is_scanset_invert ? !is_in_set : is_in_set;
      }
      if (!is_valid) is_loop_do = false;
      if (token->width != 0 && read_count >= token->width) is_loop_do = false;
      if (is_loop_do && type != C && read_count >= buf_capacity)
        extend_buffer(&is_do, &result, buf, &buf_capacity, &read_count);
      if (is_loop_do && is_do) buf[read_count] = (char)ch;
      if (is_loop_do && is_do) read_count++;
    }
    if (is_do && read_count == 0) is_do = false;
    if (is_do && read_count == 0) result = 0;
    if (is_do) in_mem_advance(in, skipped + read_count);
  }

  if (is_do && !token->is_suppress) {
    char *dest = va_arg(*args, char *);
    if (dest && read_count > 0) s21_memcpy(dest, buf, read_count);
    if (dest && read_count > 0 && type != C) dest[read_count] = '\0';
    (*assigned)++;
  }

  if (buf) free(buf);
  return result;
}

static int handle_s(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_scset(token, in, args, assigned, S);
}

static int handle_c(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_scset(token, in, args, assigned, C);
}

static int handle_scanset(const token_t *token, in_mem_t *in, va_list *args,
                          int *assigned) {
  return handle_multiple_scset(token, in, args, assigned, SET);
}

static int handle_i(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_ixp(token, in, args, assigned, I);
}

static int handle_x(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_ixp(token, in, args, assigned, X);
}

static int handle_p(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_ixp(token, in, args, assigned, P);
}

static int handle_o(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_ou(token, in, args, assigned, O);
}

static int handle_u(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_ou(token, in, args, assigned, U);
}

static int handle_f(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_feg(token, in, args, assigned);
}

static int handle_e(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_feg(token, in, args, assigned);
}

static int handle_g(const token_t *token, in_mem_t *in, va_list *args,
                    int *assigned) {
  return handle_multiple_feg(token, in, args, assigned);
}

int process_conversion(const token_t *token, in_mem_t *in, va_list *args,
                       int *assigned) {
  int result = -1;
  if (token->spec == 'n') result = handle_n(token, in, args);
  if (token->spec == 'f') result = handle_f(token, in, args, assigned);
  if (token->spec == 'e') result = handle_e(token, in, args, assigned);
  if (token->spec == 'g') result = handle_g(token, in, args, assigned);
  if (token->spec == 'd') result = handle_d(token, in, args, assigned);
  if (token->spec == 'i') result = handle_i(token, in, args, assigned);
  if (token->spec == 'X') result = handle_x(token, in, args, assigned);
  if (token->spec == 'x') result = handle_x(token, in, args, assigned);
  if (token->spec == 'p') result = handle_p(token, in, args, assigned);
  if (token->spec == 'o') result = handle_o(token, in, args, assigned);
  if (token->spec == 'u') result = handle_u(token, in, args, assigned);
  if (token->spec == 'c') result = handle_c(token, in, args, assigned);
  if (token->spec == 's') result = handle_s(token, in, args, assigned);
  if (token->spec == '[') result = handle_scanset(token, in, args, assigned);
  if (token->spec == '%') result = handle_percent(in);
  return result;
}