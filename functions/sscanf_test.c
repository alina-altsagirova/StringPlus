#include <check.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../s21_string.h"
#include "../tests.h"

START_TEST(sscanf_d_i_o_u_x_X) {
  char *str = "42 -17 052 255 0x2A 0X2A";
  int d1, d2, i1, i2, o1, o2, u1, u2, x1, x2, X1, X2;
  sscanf(str, "%d %i %o %u %x %X", &d1, &i1, &o1, &u1, &x1, &X1);
  s21_sscanf(str, "%d %i %o %u %x %X", &d2, &i2, &o2, &u2, &x2, &X2);
  ck_assert_int_eq(d1, d2);
  ck_assert_int_eq(i1, i2);
  ck_assert_int_eq(o1, o2);
  ck_assert_int_eq(u1, u2);
  ck_assert_int_eq(x1, x2);
  ck_assert_int_eq(X1, X2);
}
END_TEST

START_TEST(sscanf_length_modifiers) {
  char *str = "127 32767 2147483647 9223372036854775807";
  signed char hh1 = 0, hh2 = 0;
  short h1 = 0, h2 = 0;
  long l1 = 0, l2 = 0;
  long long ll1 = 0, ll2 = 0;
  sscanf(str, "%hhd %hd %ld %lld", &hh1, &h1, &l1, &ll1);
  s21_sscanf(str, "%hhd %hd %ld %lld", &hh2, &h2, &l2, &ll2);
  ck_assert_int_eq(hh1, hh2);
  ck_assert_int_eq(h1, h2);
  ck_assert_int_eq(l1, l2);
  ck_assert_int_eq(ll1, ll2);
}
END_TEST

START_TEST(sscanf_f_lf_Lf) {
  char *str = "3.14159 -0.001 2.5e2 1E-3";
  float f1 = 0, f2 = 0;
  double lf1 = 0, lf2 = 0;
  long double Lf1 = 0, Lf2 = 0;
  sscanf(str, "%f %lf %Lf %Lf", &f1, &lf1, &Lf1, &Lf1);
  s21_sscanf(str, "%f %lf %Lf %Lf", &f2, &lf2, &Lf2, &Lf2);
  ck_assert_double_eq_tol(f1, f2, 1e-6);
  ck_assert_double_eq_tol(lf1, lf2, 1e-9);
  ck_assert_ldouble_eq_tol(Lf1, Lf2, 1e-9);
}
END_TEST

START_TEST(sscanf_n_counter) {
  char *str = "123 45.6 test";
  int i1 = 0, i2 = 0;
  float f1 = 0, f2 = 0;
  char s1[16], s2[16];
  int n1 = 0, n2 = 0;
  int std_ret = sscanf(str, "%d %f %s %n", &i1, &f1, s1, &n1);
  int s21_ret = s21_sscanf(str, "%d %f %s %n", &i2, &f2, s2, &n2);
  ck_assert_int_eq(std_ret, s21_ret);
  ck_assert_int_eq(i1, i2);
  ck_assert_double_eq_tol(f1, f2, 1e-6);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sscanf_scanset) {
  char *str = "abc123xyz";
  char buf1[16], buf2[16];
  int std_ret = sscanf(str, "%[a-z]", buf1);
  int s21_ret = s21_sscanf(str, "%[a-z]", buf2);
  ck_assert_int_eq(std_ret, s21_ret);
  ck_assert_str_eq(buf1, buf2);
}
END_TEST

START_TEST(sscanf_suppression) {
  char *str = "123 456 789";
  int a1 = 0, a2 = 0;
  int std_ret = sscanf(str, "%*d %d %*d", &a1);
  int s21_ret = s21_sscanf(str, "%*d %d %*d", &a2);
  ck_assert_int_eq(std_ret, s21_ret);
  ck_assert_int_eq(a1, a2);
}
END_TEST

START_TEST(sscanf_pointer) {
  char *str = "0x7ffeeeee";
  void *p1 = NULL, *p2 = NULL;
  int std_ret = sscanf(str, "%p", &p1);
  int s21_ret = s21_sscanf(str, "%p", &p2);
  ck_assert_int_eq(std_ret, s21_ret);
}
END_TEST

START_TEST(sscanf_whitespace) {
  char *str = "   \t\n  42   -7   text";
  int a1 = 0, a2 = 0, b1 = 0, b2 = 0;
  char s1[16], s2[16];
  int std_ret = sscanf(str, "%d %d %s", &a1, &b1, s1);
  int s21_ret = s21_sscanf(str, "%d %d %s", &a2, &b2, s2);
  ck_assert_int_eq(std_ret, s21_ret);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(sscanf_error_cases) {
  char *str1 = "";
  char *str2 = "no_digits";
  int a1 = 0, a2 = 0;
  ck_assert_int_eq(sscanf(str1, "%d", &a1), s21_sscanf(str1, "%d", &a2));
  ck_assert_int_eq(sscanf(str2, "%d", &a1), s21_sscanf(str2, "%d", &a2));
}
END_TEST

START_TEST(sscanf_mixed_all) {
  char *str = "X:100 Y:-23.5 Z:word";
  char c1, c2;
  int i1, i2;
  float f1, f2;
  char s1[16], s2[16];
  int n1 = 0, n2 = 0;
  sscanf(str, "%c:%d Y:%f Z:%s %n", &c1, &i1, &f1, s1, &n1);
  s21_sscanf(str, "%c:%d Y:%f Z:%s %n", &c2, &i2, &f2, s2, &n2);
  ck_assert_int_eq(c1, c2);
  ck_assert_int_eq(i1, i2);
  ck_assert_double_eq_tol(f1, f2, 1e-6);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

Suite *sscanf_s(void) {
  Suite *s = suite_create("sscanf_suite");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, sscanf_d_i_o_u_x_X);
  tcase_add_test(tc, sscanf_length_modifiers);
  tcase_add_test(tc, sscanf_f_lf_Lf);
  tcase_add_test(tc, sscanf_n_counter);
  tcase_add_test(tc, sscanf_scanset);
  tcase_add_test(tc, sscanf_suppression);
  tcase_add_test(tc, sscanf_pointer);
  tcase_add_test(tc, sscanf_whitespace);
  tcase_add_test(tc, sscanf_error_cases);
  tcase_add_test(tc, sscanf_mixed_all);

  suite_add_tcase(s, tc);
  return s;
}
