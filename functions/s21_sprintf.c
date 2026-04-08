#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>

#include "../s21_string.h"

static char *s21_strcpy(char *dest, const char *src);
static void output_processing(char **ptr, int p_minus, int p_plus, int p_sharp,
                              int p_space, int p_zero, char *length, int width,
                              int presision, va_list args);
static void flags(int *i, const char *format, int *p_minus, int *p_plus,
                  int *p_sharp, int *p_space, int *p_zero);
static void width_func(int *i, int *width, const char *format, va_list *args);
static void presision_func(int *i, const char *format, va_list *args,
                           int *presision);
static void length_func(int *i, char *length, const char *format);
static void str_str(char *value, char *buffer, int presision);
static void int_str(unsigned long long value, char *buffer, int precision);
static void float_str(long double value, char *buffer, int precision);
static void exp_str(long double value, char *buffer, int precision,
                    int uppercase);
static void g_str(long double value, char *buffer, int precision,
                  int uppercase);
static void hex_str(unsigned int value, char *buffer, int precision,
                    int p_sharp, int uppercase);
static void oct_str(unsigned int value, char *buffer, int precision,
                    int p_sharp);
static void ptr_str(void *ptr_val, char *buffer);
static void reverse(char *str);
static void micro_if(char *length, va_list *args);
static void process_d_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative);
static void process_f_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative);
static void process_e_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative, int is_upper);
static void process_g_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative, int is_upper);
static void process_o_specifier(va_list args, int presision, int p_sharp,
                                char *temp);
static void process_x_specifier(va_list args, int presision, int p_sharp,
                                char *temp, int is_upper);
static void process_u_specifier(char *length, va_list args, int presision,
                                char *temp);
static void process_c_specifier(va_list args, char *temp);
static void process_s_specifier(va_list args, int presision, char *temp);
static void process_p_specifier(va_list args, char *temp);
static void process_default_specifier(char spec, char *temp);
static void process_specifier(char spec, char *length, va_list args,
                              int presision, char *temp, int *is_negative,
                              int p_sharp);
static char determine_sign_char(int is_negative, char spec, int p_plus,
                                int p_space);
static void output_with_formatting(char **ptr, char sign_char, char *temp,
                                   int width, char spec, int p_minus,
                                   int p_zero);
static void process_integer_part(long long int_part, char *int_str_buf);
static void build_final_string(long long int_part, long long frac_digits,
                               int precision, int sign, char *buffer);
static void handle_normal_float(long double value, int precision, int sign,
                                char *buffer);
static void handle_exp_special_cases(long double value, char *buffer,
                                     int uppercase, int *flag);
static void handle_zero_value(int sign, int precision, int uppercase,
                              char *buffer, int *flag);
static void calculate_exponent(long double *mantissa, int *exp);
static void process_mantissa(long double mantissa, int precision,
                             long long *mantissa_int, int *exp);
static void build_exp_string(long long mantissa_int, int precision, int exp,
                             int sign, int uppercase, char *buffer);
static void handle_g_special_cases(long double value, char *buffer,
                                   int uppercase, int *flag);
static void calculate_exponent_g(long double abs_val, int *exp);
static void use_float_format(long double value, int precision, int exp,
                             char *buffer);

static void micro_if(char *length, va_list *args) {
  if (length[0] == 'L') {
    va_arg(*args, long double);
  } else {
    va_arg(*args, double);
  }
}

static void flags(int *i, const char *format, int *p_minus, int *p_plus,
                  int *p_sharp, int *p_space, int *p_zero) {
  while (format[*i] == '-' || format[*i] == '+' || format[*i] == ' ' ||
         format[*i] == '0' || format[*i] == '#') {
    if (format[*i] == '-') {
      *p_minus = 1;
    } else if (format[*i] == '+') {
      *p_plus = 1;
    } else if (format[*i] == ' ') {
      *p_space = 1;
    } else if (format[*i] == '0') {
      *p_zero = 1;
    } else if (format[*i] == '#') {
      *p_sharp = 1;
    }
    (*i)++;
  }
}

static void width_func(int *i, int *width, const char *format, va_list *args) {
  if (format[*i] == '*') {
    *width = va_arg(*args, int);
    (*i)++;
  } else if (isdigit(format[*i])) {
    *width = 0;
    while (isdigit(format[*i])) {
      *width = *width * 10 + (format[*i] - '0');
      (*i)++;
    }
  }
}

static void process_d_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative) {
  long long value;
  if (length[0] == 'h') {
    value = (short)va_arg(args, int);
  } else if (length[0] == 'l') {
    value = va_arg(args, long);
  } else if (length[0] == 'L' || (length[0] == 'l' && length[1] == 'l')) {
    value = va_arg(args, long long);
  } else {
    value = (long long)va_arg(args, int);
  }
  if (value < 0) {
    *is_negative = 1;
    value = -value;
  }
  int_str(value, temp, presision);
}

static void process_f_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative) {
  long double value;
  if (length[0] == 'L') {
    value = va_arg(args, long double);
  } else {
    value = (long double)va_arg(args, double);
  }
  if (value < 0.0L) {
    *is_negative = 1;
    value = -value;
  }
  float_str(value, temp, presision);
}

static void process_e_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative, int is_upper) {
  long double value;
  if (length[0] == 'L') {
    value = va_arg(args, long double);
  } else {
    value = (long double)va_arg(args, double);
  }
  if (value < 0.0L) {
    *is_negative = 1;
    value = -value;
  }
  exp_str(value, temp, presision, is_upper);
}

static void process_g_specifier(char *length, va_list args, int presision,
                                char *temp, int *is_negative, int is_upper) {
  long double value;
  if (length[0] == 'L') {
    value = va_arg(args, long double);
  } else {
    value = (long double)va_arg(args, double);
  }
  if (value < 0.0L) {
    *is_negative = 1;
    value = -value;
  }
  g_str(value, temp, presision < 0 ? 6 : presision, is_upper);
}

static void process_o_specifier(va_list args, int presision, int p_sharp,
                                char *temp) {
  unsigned int value = va_arg(args, unsigned int);
  oct_str(value, temp, presision, p_sharp);
}

static void process_x_specifier(va_list args, int presision, int p_sharp,
                                char *temp, int is_upper) {
  unsigned int value = va_arg(args, unsigned int);
  hex_str(value, temp, presision, p_sharp, is_upper);
}

static void process_u_specifier(char *length, va_list args, int presision,
                                char *temp) {
  unsigned long long value;
  if (length[0] == 'h') {
    value = (unsigned short)va_arg(args, unsigned int);
  } else if (length[0] == 'l') {
    value = va_arg(args, unsigned long);
  } else if (length[0] == 'L' || (length[0] == 'l' && length[1] == 'l')) {
    value = va_arg(args, unsigned long long);
  } else {
    value = (unsigned long long)va_arg(args, unsigned int);
  }
  int_str(value, temp, presision);
}

static void process_c_specifier(va_list args, char *temp) {
  int c = va_arg(args, int);
  temp[0] = (char)c;
  temp[1] = '\0';
}

static void process_s_specifier(va_list args, int presision, char *temp) {
  char *s = va_arg(args, char *);
  str_str(s, temp, presision);
}

static void process_p_specifier(va_list args, char *temp) {
  void *p = va_arg(args, void *);
  ptr_str(p, temp);
}

static void process_default_specifier(char spec, char *temp) {
  temp[0] = spec ? spec : '%';
  temp[1] = '\0';
}

static void process_specifier(char spec, char *length, va_list args,
                              int presision, char *temp, int *is_negative,
                              int p_sharp) {
  if (spec == 'd') {
    process_d_specifier(length, args, presision, temp, is_negative);
  } else if (spec == 'f') {
    process_f_specifier(length, args, presision, temp, is_negative);
  } else if (spec == 'e') {
    process_e_specifier(length, args, presision, temp, is_negative, 0);
  } else if (spec == 'E') {
    process_e_specifier(length, args, presision, temp, is_negative, 1);
  } else if (spec == 'g') {
    process_g_specifier(length, args, presision, temp, is_negative, 0);
  } else if (spec == 'G') {
    process_g_specifier(length, args, presision, temp, is_negative, 1);
  } else if (spec == 'o') {
    process_o_specifier(args, presision, p_sharp, temp);
  } else if (spec == 'x') {
    process_x_specifier(args, presision, p_sharp, temp, 0);
  } else if (spec == 'X') {
    process_x_specifier(args, presision, p_sharp, temp, 1);
  } else if (spec == 'u') {
    process_u_specifier(length, args, presision, temp);
  } else if (spec == 'c') {
    process_c_specifier(args, temp);
  } else if (spec == 's') {
    process_s_specifier(args, presision, temp);
  } else if (spec == 'p') {
    process_p_specifier(args, temp);
  } else {
    process_default_specifier(spec, temp);
  }
}

static char determine_sign_char(int is_negative, char spec, int p_plus,
                                int p_space) {
  char sign_char = 0;
  if (is_negative) {
    sign_char = '-';
  } else if (spec == 'd' || spec == 'i' || spec == 'f' || spec == 'e' ||
             spec == 'E' || spec == 'g' || spec == 'G') {
    if (p_plus) {
      sign_char = '+';
    } else if (p_space) {
      sign_char = ' ';
    }
  }
  return sign_char;
}

static void output_with_formatting(char **ptr, char sign_char, char *temp,
                                   int width, char spec, int p_minus,
                                   int p_zero) {
  int is_char_spec = (spec == 'c');
  int num_len = is_char_spec ? 1 : (int)s21_strlen(temp);
  int content_len = num_len + (sign_char ? 1 : 0);
  int pad = (width > content_len) ? width - content_len : 0;
  char *out = *ptr;
  if (p_minus) {
    if (sign_char) *out++ = sign_char;
    if (is_char_spec) {
      *out++ = temp[0];
    } else {
      s21_strcpy(out, temp);
      out += num_len;
    }
    for (int i = 0; i < pad; i++) {
      *out++ = ' ';
    }
  } else if (p_zero && !p_minus) {
    if (sign_char) {
      *out++ = sign_char;
    }
    for (int i = 0; i < pad; i++) {
      *out++ = '0';
    }
    if (is_char_spec) {
      *out++ = temp[0];
    } else {
      s21_strcpy(out, temp);
      out += num_len;
    }
  } else {
    for (int i = 0; i < pad; i++) {
      *out++ = ' ';
    }
    if (sign_char) {
      *out++ = sign_char;
    }
    if (is_char_spec) {
      *out++ = temp[0];
    } else {
      s21_strcpy(out, temp);
      out += num_len;
    }
  }

  *ptr = out;
}

static void output_processing(char **ptr, int p_minus, int p_plus, int p_sharp,
                              int p_space, int p_zero, char *length, int width,
                              int presision, va_list args) {
  char temp[256] = {0};
  char spec = 0;
  if (length[1] != '\0') {
    spec = length[1];
  } else if (length[0] != '\0') {
    spec = length[0];
  }
  int is_negative = 0;
  process_specifier(spec, length, args, presision, temp, &is_negative, p_sharp);
  char sign_char = determine_sign_char(is_negative, spec, p_plus, p_space);
  output_with_formatting(ptr, sign_char, temp, width, spec, p_minus, p_zero);
}

static void str_str(char *value, char *buffer, int presision) {
  if (value == s21_null) {
    value = "(null)";
  }
  int i = 0;
  while (value[i] != '\0' && (presision < 0 || i < presision)) {
    buffer[i] = value[i];
    i++;
  }
  buffer[i] = '\0';
}

static void int_str(unsigned long long value, char *buffer, int precision) {
  int flag = 0;
  if (value == 0) {
    if (precision == 0) {
      buffer[0] = '\0';
    } else {
      int num_zeros = (precision > 0) ? precision : 1;
      for (int i = 0; i < num_zeros; i++) {
        buffer[i] = '0';
      }
      buffer[num_zeros] = '\0';
    }
    flag = 1;
  }
  if (!flag) {
    char temp[64];
    int i = 0;
    unsigned long long num = value;
    while (num > 0) {
      temp[i++] = '0' + (num % 10);
      num /= 10;
    }
    while (i < precision) {
      temp[i++] = '0';
    }
    int pos = 0;
    for (int j = i - 1; j >= 0; j--) {
      buffer[pos++] = temp[j];
    }
    buffer[pos] = '\0';
  }
}

static void handle_special_cases(long double value, char *buffer, int *flag) {
  *flag = 0;
  if (isnan(value)) {
    s21_strcpy(buffer, "nan");
    *flag = 1;
  }
  if (isinf(value)) {
    if (value < 0) {
      s21_strcpy(buffer, "-inf");
    } else {
      s21_strcpy(buffer, "inf");
    }
    *flag = 1;
  }
}

static void process_integer_part(long long int_part, char *int_str_buf) {
  if (int_part == 0) {
    s21_strcpy(int_str_buf, "0");
  } else {
    char *p = int_str_buf;
    long long n = int_part;
    while (n) {
      *p++ = '0' + (n % 10);
      n /= 10;
    }
    *p = '\0';
    reverse(int_str_buf);
  }
}

static void build_final_string(long long int_part, long long frac_digits,
                               int precision, int sign, char *buffer) {
  char int_str_buf[64];
  process_integer_part(int_part, int_str_buf);
  int pos = 0;
  if (sign) {
    buffer[pos++] = '-';
  }
  s21_strcpy(buffer + pos, int_str_buf);
  pos += s21_strlen(int_str_buf);
  if (precision > 0) {
    buffer[pos++] = '.';
    for (int i = precision - 1; i >= 0; i--) {
      buffer[pos + i] = '0' + (frac_digits % 10);
      frac_digits /= 10;
    }
    pos += precision;
  }
  buffer[pos] = '\0';
}

static void handle_normal_float(long double value, int precision, int sign,
                                char *buffer) {
  long long int_part = (long long)value;
  long double frac_part = value - (long double)int_part;
  long long frac_digits;
  long double scale = 1.0L;
  for (int i = 0; i < precision; i++) {
    scale *= 10.0L;
  }
  frac_digits = (long long)(frac_part * scale + 0.5L);
  for (int i = 0; i < precision; i++) {
    scale *= 10.0L;
  }
  if (frac_digits >= (long long)scale) {
    int_part++;
    frac_digits = 0;
  }
  build_final_string(int_part, frac_digits, precision, sign, buffer);
}

static void float_str(long double value, char *buffer, int precision) {
  int flag = 0;
  handle_special_cases(value, buffer, &flag);
  if (!flag) {
    int sign = (value < 0.0L);
    if (sign) {
      value = -value;
    }
    if (precision < 0) {
      precision = 6;
    }
    if (value <= (long double)LONG_MAX && value >= 0.0L) {
      handle_normal_float(value, precision, sign, buffer);
    } else {
      exp_str((sign ? -value : value), buffer, precision, 0);
    }
  }
}

static void handle_exp_special_cases(long double value, char *buffer,
                                     int uppercase, int *flag) {
  *flag = 0;
  if (value != value) {
    s21_strcpy(buffer, uppercase ? "NAN" : "nan");
    *flag = 1;
  }
  if ((value == __builtin_infl() || value == -__builtin_infl()) && !(*flag)) {
    if (value < 0) {
      s21_strcpy(buffer, uppercase ? "-INF" : "-inf");
    } else {
      s21_strcpy(buffer, uppercase ? "INF" : "inf");
    }
    *flag = 1;
  }
}

static void handle_zero_value(int sign, int precision, int uppercase,
                              char *buffer, int *flag) {
  int pos = 0;
  if (sign) {
    buffer[pos++] = '-';
  }
  buffer[pos++] = '0';
  if (precision > 0) {
    buffer[pos++] = '.';
    for (int i = 0; i < precision; i++) {
      buffer[pos++] = '0';
    }
  }
  buffer[pos++] = uppercase ? 'E' : 'e';
  buffer[pos++] = '+';
  buffer[pos++] = '0';
  buffer[pos++] = '0';
  buffer[pos] = '\0';
  *flag = 1;
}

static void calculate_exponent(long double *mantissa, int *exp) {
  int iter = 0;
  const int MAX_ITER = 1000;
  if (*mantissa >= 1.0L) {
    while (*mantissa >= 10.0L && iter++ < MAX_ITER) {
      *mantissa /= 10.0L;
      (*exp)++;
    }
  } else if (*mantissa > 0.0L) {
    while (*mantissa < 1.0L && iter++ < MAX_ITER) {
      *mantissa *= 10.0L;
      (*exp)--;
    }
  }
}

static void process_mantissa(long double mantissa, int precision,
                             long long *mantissa_int, int *exp) {
  long double scale = 1.0L;
  for (int i = 0; i < precision; i++) {
    scale *= 10.0L;
  }
  long double scaled = mantissa * scale;
  if (scaled >= 0.0L) {
    *mantissa_int = (long long)(scaled + 0.5L);
  } else {
    *mantissa_int = (long long)(scaled - 0.5L);
  }
  if (*mantissa_int < 0) {
    *mantissa_int = 0;
  }
  if (*mantissa_int >= (long long)(10.0L * scale)) {
    *mantissa_int = (long long)scale;
    (*exp)++;
  }
}

static void build_exp_string(long long mantissa_int, int precision, int exp,
                             int sign, int uppercase, char *buffer) {
  long long scale = 1;
  for (int i = 0; i < precision; i++) {
    scale *= 10;
  }
  long long first = mantissa_int / scale;
  long long frac_part = mantissa_int % scale;
  int pos = 0;
  if (sign) {
    buffer[pos++] = '-';
  }
  buffer[pos++] = '0' + (int)first;
  if (precision > 0) {
    buffer[pos++] = '.';
    for (int i = precision - 1; i >= 0; i--) {
      buffer[pos + i] = '0' + (frac_part % 10);
      frac_part /= 10;
    }
    pos += precision;
  }
  buffer[pos++] = uppercase ? 'E' : 'e';
  if (exp >= 0) {
    buffer[pos++] = '+';
  } else {
    buffer[pos++] = '-';
    exp = -exp;
  }
  buffer[pos] = '0' + (exp / 10);
  buffer[pos + 1] = '0' + (exp % 10);
  pos += 2;
  buffer[pos] = '\0';
}

static void exp_str(long double value, char *buffer, int precision,
                    int uppercase) {
  int flag = 0;
  int sign = 0;
  handle_exp_special_cases(value, buffer, uppercase, &flag);
  if (!flag) {
    if (value < 0) {
      sign = 1;
      value = -value;
    }
    if (precision < 0) {
      precision = 6;
    }
    if (value == 0.0L) {
      handle_zero_value(sign, precision, uppercase, buffer, &flag);
      flag = 1;
    }
  }
  if (!flag) {
    int exp = 0;
    long double mantissa = value;
    calculate_exponent(&mantissa, &exp);
    long long mantissa_int;
    process_mantissa(mantissa, precision, &mantissa_int, &exp);
    build_exp_string(mantissa_int, precision, exp, sign, uppercase, buffer);
  }
}

static void hex_str(unsigned int value, char *buffer, int precision,
                    int p_sharp, int uppercase) {
  int flag = 1;
  if (value == 0) {
    if (precision == 0) {
      if (p_sharp) {
        buffer[0] = '0';
        buffer[1] = uppercase ? 'X' : 'x';
        buffer[2] = '\0';
      } else {
        buffer[0] = '\0';
      }
      flag = 0;
    }
    if (flag) {
      int num_digits = (precision > 0) ? precision : 1;
      for (int i = 0; i < num_digits; i++) {
        buffer[i] = '0';
      }
      buffer[num_digits] = '\0';
      flag = 0;
    }
  }
  if (flag) {
    char temp[33];
    int len = 0;
    unsigned int v = value;
    while (v) {
      int digit = v & 0xF;
      if (digit < 10)
        temp[len++] = '0' + digit;
      else
        temp[len++] = (uppercase ? 'A' : 'a') + (digit - 10);
      v >>= 4;
    }
    int min_digits = (precision > len) ? precision : len;
    int pos = 0;
    if (p_sharp) {
      buffer[pos++] = '0';
      buffer[pos++] = uppercase ? 'X' : 'x';
    }
    int leading_zeros = min_digits - len;
    for (int i = 0; i < leading_zeros; i++) {
      buffer[pos++] = '0';
    }
    for (int i = len - 1; i >= 0; i--) {
      buffer[pos++] = temp[i];
    }
    buffer[pos] = '\0';
  }
}

static void handle_g_special_cases(long double value, char *buffer,
                                   int uppercase, int *flag) {
  if (value != value) {
    s21_strcpy(buffer, uppercase ? "NAN" : "nan");
    *flag = 1;
  }
  if ((value == __builtin_infl() || value == -__builtin_infl()) && !(*flag)) {
    if (value < 0) {
      s21_strcpy(buffer, uppercase ? "-INF" : "-inf");
    } else {
      s21_strcpy(buffer, uppercase ? "INF" : "inf");
    }
    *flag = 1;
  }
}

static void calculate_exponent_g(long double abs_val, int *exp) {
  int count = 0;
  long double tmp = abs_val;
  if (tmp >= 1.0L) {
    while (tmp >= 10.0L && count < 100) {
      tmp /= 10.0L;
      (*exp)++;
      count++;
    }
  } else {
    while (tmp < 1.0L && count < 100) {
      tmp *= 10.0L;
      (*exp)--;
      count++;
    }
  }
}

static void use_float_format(long double value, int precision, int exp,
                             char *buffer) {
  char temp[256];
  int frac_digits = precision - (exp + 1);
  if (frac_digits < 0) {
    frac_digits = 0;
  }
  float_str(value, temp, frac_digits);
  int len = (int)s21_strlen(temp);
  while (len > 0 && temp[len - 1] == '0') {
    len--;
  }
  if (len > 0 && temp[len - 1] == '.') {
    len--;
  }
  temp[len] = '\0';
  s21_strcpy(buffer, temp);
}

static void g_str(long double value, char *buffer, int precision,
                  int uppercase) {
  int flag = 0;
  long double abs_val = value < 0 ? -value : value;
  handle_g_special_cases(value, buffer, uppercase, &flag);
  if (!flag) {
    if (precision <= 0) {
      precision = 1;
    }
    if (abs_val == 0.0L) {
      s21_strcpy(buffer, "0");
      flag = 1;
    }
  }
  if (!flag) {
    int exp = 0;
    calculate_exponent_g(abs_val, &exp);
    int use_exp = (exp < -4 || exp >= precision);
    if (!use_exp) {
      use_float_format(value, precision, exp, buffer);
    } else {
      char temp[256];
      exp_str(value, temp, precision - 1, uppercase);
      s21_strcpy(buffer, temp);
    }
  }
}

static void oct_str(unsigned int value, char *buffer, int precision,
                    int p_sharp) {
  int flag = 0;
  if (value == 0) {
    if (precision == 0) {
      s21_strcpy(buffer, "0");
    } else if (precision > 0) {
      for (int i = 0; i < precision; i++) {
        buffer[i] = '0';
      }
      buffer[precision] = '\0';
    } else {
      s21_strcpy(buffer, "0");
    }
    flag = 1;
  }
  if (!flag) {
    char digits[33];
    int i = 0;
    unsigned int v = value;
    while (v) {
      digits[i++] = '0' + (v & 7);
      v >>= 3;
    }
    int pos = 0;
    if (p_sharp) {
      buffer[pos++] = '0';
    }
    int num_digits = i;
    int min_digits = (precision > num_digits) ? precision : num_digits;
    for (int k = 0; k < min_digits - num_digits; k++) {
      buffer[pos++] = '0';
    }
    for (int k = i - 1; k >= 0; k--) {
      buffer[pos++] = digits[k];
    }
    buffer[pos] = '\0';
  }
}

// static void ptr_str(void *ptr_val, char *buffer) {
//   int flag = 1;
//   if (ptr_val == s21_null) {
//     s21_strcpy(buffer, "0x0");
//     flag = 0;
//   }
//   if (flag) {
//     uintptr_t addr = (uintptr_t)ptr_val;
//     int pos = 0;
//     buffer[pos++] = '0';
//     buffer[pos++] = 'x';
//     if (addr == 0) {
//       buffer[pos++] = '0';
//     } else {
//       char temp[32];
//       int i = 0;
//       while (addr) {
//         int digit = addr & 0xF;
//         temp[i++] = (digit < 10) ? ('0' + digit) : ('a' + digit - 10);
//         addr >>= 4;
//       }
//       for (int j = i - 1; j >= 0; j--) {
//         buffer[pos++] = temp[j];
//       }
//     }
//     buffer[pos] = '\0';
//   }
// }

// FOR GNU
static void ptr_str(void *ptr_val, char *buffer) {
  if (ptr_val == s21_null) {
    s21_strcpy(buffer, "(nil)");
  } else {
    uintptr_t addr = (uintptr_t)ptr_val;
    int pos = 0;
    buffer[pos++] = '0';
    buffer[pos++] = 'x';
    if (addr == 0) {
      buffer[pos++] = '0';
    } else {
      char temp[32];
      int i = 0;
      while (addr) {
        int digit = addr & 0xF;
        temp[i++] = (digit < 10) ? ('0' + digit) : ('a' + digit - 10);
        addr >>= 4;
      }
      for (int j = i - 1; j >= 0; j--) {
        buffer[pos++] = temp[j];
      }
    }
    buffer[pos] = '\0';
  }
}

static char *s21_strcpy(char *dest, const char *src) {
  char *ret = dest;
  while ((*dest++ = *src++) != '\0');
  return ret;
}

static void presision_func(int *i, const char *format, va_list *args,
                           int *presision) {
  if (format[*i] == '.') {
    (*i)++;
    if (format[*i] == '*') {
      *presision = va_arg(*args, int);
      (*i)++;
    } else if (isdigit(format[*i])) {
      *presision = 0;
      while (isdigit(format[*i])) {
        *presision = *presision * 10 + (format[*i] - '0');
        (*i)++;
      }
    } else {
      (*presision) = 0;
    }
  }
}

static void length_func(int *i, char *length, const char *format) {
  if (format[*i] == 'h' || format[*i] == 'l' || format[*i] == 'L') {
    length[0] = format[*i];
    (*i)++;
  }
  if (format[*i] != '\0') {
    length[1] = format[*i];
    (*i)++;
  }
}

static void reverse(char *str) {
  int flag = 1;
  if (str == s21_null) {
    flag = 0;
  }
  if (flag) {
    int len = 0;
    while (str[len] != '\0') {
      len++;
    }
    for (int i = 0; i < len / 2; i++) {
      char temp = str[i];
      str[i] = str[len - 1 - i];
      str[len - 1 - i] = temp;
    }
  }
}

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);
  char *ptr = str;
  int i = 0;
  while (format[i] != '\0') {
    const bool is_percent = (format[i] == '%');
    if (is_percent) i++;
    if (is_percent && format[i] == '%') {
      *ptr++ = '%';
      i++;
    } else if (is_percent) {
      int p_minus = 0, p_plus = 0, p_space = 0, p_zero = 0, p_sharp = 0;
      int width = -1, presision = -1;
      char length[3] = {0};
      flags(&i, format, &p_minus, &p_plus, &p_sharp, &p_space, &p_zero);
      width_func(&i, &width, format, &args);
      presision_func(&i, format, &args, &presision);
      length_func(&i, length, format);
      output_processing(&ptr, p_minus, p_plus, p_sharp, p_space, p_zero, length,
                        width, presision, args);
      char spec = length[1] ? length[1] : length[0];
      if (spec == 's' || spec == 'p') {
        va_arg(args, void *);
      } else if (spec == 'd' || spec == 'i' || spec == 'c') {
        va_arg(args, int);
      } else if (spec == 'u' || spec == 'o' || spec == 'x' || spec == 'X') {
        va_arg(args, unsigned int);
      } else if (spec == 'f' || spec == 'e' || spec == 'E' || spec == 'g' ||
                 spec == 'G') {
        micro_if(length, &args);
      }
    }
    if (!is_percent) {
      *ptr++ = format[i++];
    }
  }
  *ptr = '\0';
  va_end(args);
  return ptr - str;
}