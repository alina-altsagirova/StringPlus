#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(memcmp_greater) {
  int num1[] = {1, 2, 3};
  int num2[] = {1, 2, 4};
  ck_assert_int_eq(s21_memcmp(num2, num1, 12), memcmp(num2, num1, 12));
}
END_TEST

START_TEST(memcmp_less) {
  int num1[] = {1, 2, 3};
  int num2[] = {1, 2, 4};
  ck_assert_int_eq(s21_memcmp(num1, num2, 12), memcmp(num1, num2, 12));
}
END_TEST

START_TEST(memcmp_equal) {
  int num1[] = {1, 2, 3};
  ck_assert_int_eq(s21_memcmp(num1, num1, 12), memcmp(num1, num1, 12));
}
END_TEST

Suite *memcmp_s(void) {
  Suite *s = suite_create("memcmp_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, memcmp_greater);
  tcase_add_test(tc, memcmp_less);
  tcase_add_test(tc, memcmp_equal);
  suite_add_tcase(s, tc);
  return s;
}