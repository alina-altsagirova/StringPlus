#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
#include "../tests.h"

#define BUFFER_SIZE 512

START_TEST(test_percent) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "100%%");
  r2 = s21_sprintf(buf2, "100%%");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);

  r1 = sprintf(buf1, "%%");
  r2 = s21_sprintf(buf2, "%%");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);

  r1 = sprintf(buf1, "a%%b");
  r2 = s21_sprintf(buf2, "a%%b");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);

  r1 = sprintf(buf1, "%%%%");
  r2 = s21_sprintf(buf2, "%%%%");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);

  r1 = sprintf(buf1, "50%% success");
  r2 = s21_sprintf(buf2, "50%% success");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_d) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%d", INT_MAX);
  r2 = s21_sprintf(buf2, "%d", INT_MAX);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%d", INT_MIN);
  r2 = s21_sprintf(buf2, "%d", INT_MIN);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+d", 42);
  r2 = s21_sprintf(buf2, "%+d", 42);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+d", 0);
  r2 = s21_sprintf(buf2, "%+d", 0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "% d", -7);
  r2 = s21_sprintf(buf2, "% d", -7);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%5d", 123);
  r2 = s21_sprintf(buf2, "%5d", 123);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%2d", -12345);
  r2 = s21_sprintf(buf2, "%2d", -12345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%05d", -7);
  r2 = s21_sprintf(buf2, "%05d", -7);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-5d", -700);
  r2 = s21_sprintf(buf2, "%-5d", -700);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%8.5d", -123);
  r2 = s21_sprintf(buf2, "%8.5d", -123);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+8.5d", -21);
  r2 = s21_sprintf(buf2, "%+8.5d", -21);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_u) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%u", 0U);
  r2 = s21_sprintf(buf2, "%u", 0U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%u", 42U);
  r2 = s21_sprintf(buf2, "%u", 42U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%u", UINT_MAX);
  r2 = s21_sprintf(buf2, "%u", UINT_MAX);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%5u", 123U);
  r2 = s21_sprintf(buf2, "%5u", 123U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-5u", 123U);
  r2 = s21_sprintf(buf2, "%-5u", 123U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.5u", 7U);
  r2 = s21_sprintf(buf2, "%.5u", 7U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_s) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%s", "");
  r2 = s21_sprintf(buf2, "%s", "");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.3s", "world");
  r2 = s21_sprintf(buf2, "%.3s", "world");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-8s", "test");
  r2 = s21_sprintf(buf2, "%-8s", "test");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%s", "verylongstringthatexceedsthelimit");
  r2 = s21_sprintf(buf2, "%s", "verylongstringthatexceedsthelimit");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.100s", "short");
  r2 = s21_sprintf(buf2, "%.100s", "short");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-100s", "short");
  r2 = s21_sprintf(buf2, "%-100s", "short");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%1.100s", "test");
  r2 = s21_sprintf(buf2, "%1.100s", "test");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%s", "line1\nline2");
  r2 = s21_sprintf(buf2, "%s", "line1\nline2");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%s%s%s", "a", "b", "c");
  r2 = s21_sprintf(buf2, "%s%s%s", "a", "b", "c");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2s %.4s", "hello", "world");
  r2 = s21_sprintf(buf2, "%.2s %.4s", "hello", "world");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%3s %-3s", "a", "b");
  r2 = s21_sprintf(buf2, "%3s %-3s", "a", "b");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_x) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%x", 0U);
  r2 = s21_sprintf(buf2, "%x", 0U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%x", 255U);
  r2 = s21_sprintf(buf2, "%x", 255U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%#x", 16U);
  r2 = s21_sprintf(buf2, "%#x", 16U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%5x", 10U);
  r2 = s21_sprintf(buf2, "%5x", 10U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.8x", 0xABU);
  r2 = s21_sprintf(buf2, "%.8x", 0xABU);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-6x", 0xFU);
  r2 = s21_sprintf(buf2, "%-6x", 0xFU);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_X) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%X", 0U);
  r2 = s21_sprintf(buf2, "%X", 0U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%X", 255U);
  r2 = s21_sprintf(buf2, "%X", 255U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%#X", 16U);
  r2 = s21_sprintf(buf2, "%#X", 16U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%5X", 10U);
  r2 = s21_sprintf(buf2, "%5X", 10U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.8X", 0xABU);
  r2 = s21_sprintf(buf2, "%.8X", 0xABU);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-6X", 0xFU);
  r2 = s21_sprintf(buf2, "%-6X", 0xFU);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_o) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%o", 0U);
  r2 = s21_sprintf(buf2, "%o", 0U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%o", 64U);
  r2 = s21_sprintf(buf2, "%o", 64U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%#o", 8U);
  r2 = s21_sprintf(buf2, "%#o", 8U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%5o", 7U);
  r2 = s21_sprintf(buf2, "%5o", 7U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.6o", 012U);
  r2 = s21_sprintf(buf2, "%.6o", 012U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-5o", 077U);
  r2 = s21_sprintf(buf2, "%-5o", 077U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_f) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%f", 0.0);
  r2 = s21_sprintf(buf2, "%f", 0.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%f", -123.456);
  r2 = s21_sprintf(buf2, "%f", -123.456);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2f", 3.14159);
  r2 = s21_sprintf(buf2, "%.2f", 3.14159);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%8.3f", 12.3456);
  r2 = s21_sprintf(buf2, "%8.3f", 12.3456);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+f", 5.5);
  r2 = s21_sprintf(buf2, "%+f", 5.5);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%08.2f", 3.14);
  r2 = s21_sprintf(buf2, "%08.2f", 3.14);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+-15.8f", 1234567.89012345);
  r2 = s21_sprintf(buf2, "%+-15.8f", 1234567.89012345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "% 015.5f", -98765.43210);
  r2 = s21_sprintf(buf2, "% 015.5f", -98765.43210);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "Value: %+.3f, Precision: %.6f", 7.8912, 0.000456);
  r2 = s21_sprintf(buf2, "Value: %+.3f, Precision: %.6f", 7.8912, 0.000456);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%f vs %.2f vs %10.4f", 3.1415926535, 3.1415926535,
               3.1415926535);
  r2 = s21_sprintf(buf2, "%f vs %.2f vs %10.4f", 3.1415926535, 3.1415926535,
                   3.1415926535);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_e) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%e", 0.0);
  r2 = s21_sprintf(buf2, "%e", 0.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%e", 123456.0);
  r2 = s21_sprintf(buf2, "%e", 123456.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%e", 0.000123);
  r2 = s21_sprintf(buf2, "%e", 0.000123);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2e", 1.2345);
  r2 = s21_sprintf(buf2, "%.2e", 1.2345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+e", -1.0);
  r2 = s21_sprintf(buf2, "%+e", -1.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%12.3e", 9.876543);
  r2 = s21_sprintf(buf2, "%12.3e", 9.876543);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_E) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%E", 0.0);
  r2 = s21_sprintf(buf2, "%E", 0.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%E", 123456.0);
  r2 = s21_sprintf(buf2, "%E", 123456.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%E", 0.000123);
  r2 = s21_sprintf(buf2, "%E", 0.000123);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2E", 1.2345);
  r2 = s21_sprintf(buf2, "%.2E", 1.2345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+E", -1.0);
  r2 = s21_sprintf(buf2, "%+E", -1.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%12.3E", 9.876543);
  r2 = s21_sprintf(buf2, "%12.3E", 9.876543);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_g) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%g", 123.0);
  r2 = s21_sprintf(buf2, "%g", 123.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%g", 0.000123);
  r2 = s21_sprintf(buf2, "%g", 0.000123);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%g", 123456789.0);
  r2 = s21_sprintf(buf2, "%g", 123456789.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2g", 123.456);
  r2 = s21_sprintf(buf2, "%.2g", 123.456);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2g", 0.00012345);
  r2 = s21_sprintf(buf2, "%.2g", 0.00012345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%10.3g", 1.234567);
  r2 = s21_sprintf(buf2, "%10.3g", 1.234567);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_G) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%G", 123.0);
  r2 = s21_sprintf(buf2, "%G", 123.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%G", 0.000123);
  r2 = s21_sprintf(buf2, "%G", 0.000123);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%G", 123456789.0);
  r2 = s21_sprintf(buf2, "%G", 123456789.0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2G", 123.456);
  r2 = s21_sprintf(buf2, "%.2G", 123.456);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2G", 0.00012345);
  r2 = s21_sprintf(buf2, "%.2G", 0.00012345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%10.3G", 1.234567);
  r2 = s21_sprintf(buf2, "%10.3G", 1.234567);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_c) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%c", 'A');
  r2 = s21_sprintf(buf2, "%c", 'A');
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%c", ' ');
  r2 = s21_sprintf(buf2, "%c", ' ');
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%3c", 'X');
  r2 = s21_sprintf(buf2, "%3c", 'X');
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-3c", 'Y');
  r2 = s21_sprintf(buf2, "%-3c", 'Y');
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%c", '\0');
  r2 = s21_sprintf(buf2, "%c", '\0');
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%5c", '!');
  r2 = s21_sprintf(buf2, "%5c", '!');
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_p) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;
  int x = 42;

  r1 = sprintf(buf1, "%p", (void *)&x);
  r2 = s21_sprintf(buf2, "%p", (void *)&x);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%p", NULL);
  r2 = s21_sprintf(buf2, "%p", NULL);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%15p", (void *)&x);
  r2 = s21_sprintf(buf2, "%15p", (void *)&x);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%-15p", (void *)&x);
  r2 = s21_sprintf(buf2, "%-15p", (void *)&x);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%p", (void *)0x1234);
  r2 = s21_sprintf(buf2, "%p", (void *)0x1234);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%p", (void *)0);
  r2 = s21_sprintf(buf2, "%p", (void *)0);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_pres_star) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%.*d", 5, 42);
  r2 = s21_sprintf(buf2, "%.*d", 5, 42);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.*f", 3, 3.14159);
  r2 = s21_sprintf(buf2, "%.*f", 3, 3.14159);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.*s", 4, "hello");
  r2 = s21_sprintf(buf2, "%.*s", 4, "hello");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.*x", 6, 0xAB);
  r2 = s21_sprintf(buf2, "%.*x", 6, 0xAB);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.*e", 2, 123.456);
  r2 = s21_sprintf(buf2, "%.*e", 2, 123.456);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.*g", 3, 0.00012345);
  r2 = s21_sprintf(buf2, "%.*g", 3, 0.00012345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_w_star) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%*d", 6, 42);
  r2 = s21_sprintf(buf2, "%*d", 6, 42);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%*s", 8, "hi");
  r2 = s21_sprintf(buf2, "%*s", 8, "hi");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%*f", 10, 3.14);
  r2 = s21_sprintf(buf2, "%*f", 10, 3.14);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%*c", 4, 'A');
  r2 = s21_sprintf(buf2, "%*c", 4, 'A');
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%*x", 7, 0xFF);
  r2 = s21_sprintf(buf2, "%*x", 7, 0xFF);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%*p", 12, (void *)0x1234);
  r2 = s21_sprintf(buf2, "%*p", 12, (void *)0x1234);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_l) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%ld", 1234567890L);
  r2 = s21_sprintf(buf2, "%ld", 1234567890L);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%ld", -1234567890L);
  r2 = s21_sprintf(buf2, "%ld", -1234567890L);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%lu", 4294967295UL);
  r2 = s21_sprintf(buf2, "%lu", 4294967295UL);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%lx", 0xABCDEFUL);
  r2 = s21_sprintf(buf2, "%lx", 0xABCDEFUL);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%lo", 01234567UL);
  r2 = s21_sprintf(buf2, "%lo", 01234567UL);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+ld", 999L);
  r2 = s21_sprintf(buf2, "%+ld", 999L);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_L) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;
  long double ld = 1.23456789e10L;

  r1 = sprintf(buf1, "%Lf", ld);
  r2 = s21_sprintf(buf2, "%Lf", ld);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%Le", ld);
  r2 = s21_sprintf(buf2, "%Le", ld);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%LE", ld);
  r2 = s21_sprintf(buf2, "%LE", ld);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%Lg", ld);
  r2 = s21_sprintf(buf2, "%Lg", ld);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%LG", ld);
  r2 = s21_sprintf(buf2, "%LG", ld);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.3Lf", 3.1415926535L);
  r2 = s21_sprintf(buf2, "%.3Lf", 3.1415926535L);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_w) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%5d", 42);
  r2 = s21_sprintf(buf2, "%5d", 42);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%8s", "test");
  r2 = s21_sprintf(buf2, "%8s", "test");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%10f", 3.14);
  r2 = s21_sprintf(buf2, "%10f", 3.14);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%6x", 0xFF);
  r2 = s21_sprintf(buf2, "%6x", 0xFF);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%7p", (void *)0x1234);
  r2 = s21_sprintf(buf2, "%7p", (void *)0x1234);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%4c", 'Z');
  r2 = s21_sprintf(buf2, "%4c", 'Z');
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_presision) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%.5d", 42);
  r2 = s21_sprintf(buf2, "%.5d", 42);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.3f", 3.14159);
  r2 = s21_sprintf(buf2, "%.3f", 3.14159);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.4s", "hello world");
  r2 = s21_sprintf(buf2, "%.4s", "hello world");
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.6x", 0xAB);
  r2 = s21_sprintf(buf2, "%.6x", 0xAB);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.2e", 123.456);
  r2 = s21_sprintf(buf2, "%.2e", 123.456);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%.0f", 2.9);
  r2 = s21_sprintf(buf2, "%.0f", 2.9);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_h) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%hd", (short)-12345);
  r2 = s21_sprintf(buf2, "%hd", (short)-12345);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%hd", (short)30000);
  r2 = s21_sprintf(buf2, "%hd", (short)30000);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%hu", (unsigned short)65000);
  r2 = s21_sprintf(buf2, "%hu", (unsigned short)65000);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%hx", (unsigned short)0xABCD);
  r2 = s21_sprintf(buf2, "%hx", (unsigned short)0xABCD);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%ho", (unsigned short)0777);
  r2 = s21_sprintf(buf2, "%ho", (unsigned short)0777);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%+hd", (short)100);
  r2 = s21_sprintf(buf2, "%+hd", (short)100);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sharp) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%#x", 255U);
  r2 = s21_sprintf(buf2, "%#x", 255U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%#X", 16U);
  r2 = s21_sprintf(buf2, "%#X", 16U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%#o", 64U);
  r2 = s21_sprintf(buf2, "%#o", 64U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%#o", 0U);
  r2 = s21_sprintf(buf2, "%#o", 0U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%#x", 0U);
  r2 = s21_sprintf(buf2, "%#x", 0U);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_zero) {
  char buf1[BUFFER_SIZE], buf2[BUFFER_SIZE];
  int r1, r2;

  r1 = sprintf(buf1, "%05d", 42);
  r2 = s21_sprintf(buf2, "%05d", 42);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%08.2f", 3.14);
  r2 = s21_sprintf(buf2, "%08.2f", 3.14);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%06x", 0xAB);
  r2 = s21_sprintf(buf2, "%06x", 0xAB);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
  r1 = sprintf(buf1, "%0+7d", 123);
  r2 = s21_sprintf(buf2, "%0+7d", 123);
  ck_assert_str_eq(buf1, buf2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

Suite *sprintf_test(void) {
  Suite *suite = suite_create("s21_sprintf");
  TCase *tc = tcase_create("sprintf_tc");

  tcase_add_test(tc, test_percent);
  tcase_add_test(tc, test_d);
  tcase_add_test(tc, test_u);
  tcase_add_test(tc, test_s);
  tcase_add_test(tc, test_x);
  tcase_add_test(tc, test_X);
  tcase_add_test(tc, test_o);
  tcase_add_test(tc, test_f);
  tcase_add_test(tc, test_e);
  tcase_add_test(tc, test_E);
  tcase_add_test(tc, test_g);
  tcase_add_test(tc, test_G);
  tcase_add_test(tc, test_c);
  tcase_add_test(tc, test_p);
  tcase_add_test(tc, test_pres_star);
  tcase_add_test(tc, test_w_star);
  tcase_add_test(tc, test_l);
  tcase_add_test(tc, test_L);
  tcase_add_test(tc, test_w);
  tcase_add_test(tc, test_presision);
  tcase_add_test(tc, test_h);
  tcase_add_test(tc, test_sharp);
  tcase_add_test(tc, test_zero);

  suite_add_tcase(suite, tc);
  return suite;
}