#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strrchr_end) {
  ck_assert_str_eq(s21_strrchr("hewo", 'o'), strrchr("hewo", 'o'));
}
END_TEST

START_TEST(strrchr_start) {
  ck_assert_str_eq(s21_strrchr("hewo", 'h'), strrchr("hewo", 'h'));
}
END_TEST

START_TEST(strrchr_mid) {
  ck_assert_str_eq(s21_strrchr("hewo", 'w'), strrchr("hewo", 'w'));
}
END_TEST

START_TEST(strrchr_nfound) {
  ck_assert_ptr_eq(s21_strrchr("hewo", 'x'), strrchr("hewo", 'x'));
}
END_TEST

START_TEST(strrchr_null) {
  ck_assert_str_eq(s21_strrchr("lol", '\0'), strrchr("lol", '\0'));
}
END_TEST

START_TEST(strrchr_multi) {
  ck_assert_str_eq(s21_strrchr("hewohewohewo", 'h'),
                   strrchr("hewohewohewo", 'h'));
}
END_TEST

Suite *strrchr_s(void) {
  Suite *s = suite_create("strrchr_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strrchr_end);
  tcase_add_test(tc, strrchr_start);
  tcase_add_test(tc, strrchr_mid);
  tcase_add_test(tc, strrchr_nfound);
  tcase_add_test(tc, strrchr_null);
  tcase_add_test(tc, strrchr_multi);
  suite_add_tcase(s, tc);
  return s;
}