#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strcspn_found1) {
  ck_assert_uint_eq(s21_strcspn("hewo", "wo"), strcspn("hewo", "wo"));
}
END_TEST

START_TEST(strcspn_found2) {
  ck_assert_uint_eq(s21_strcspn("hewo", "ow"), strcspn("hewo", "ow"));
}
END_TEST

START_TEST(strcspn_nfound) {
  ck_assert_uint_eq(s21_strcspn("hewo", "x"), strcspn("hewo", "x"));
}
END_TEST

Suite *strcspn_s(void) {
  Suite *s = suite_create("strcspn_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strcspn_found1);
  tcase_add_test(tc, strcspn_found2);
  tcase_add_test(tc, strcspn_nfound);
  suite_add_tcase(s, tc);
  return s;
}