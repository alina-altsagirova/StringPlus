#include <check.h>
#include <string.h>

#include "../s21_string.h"
#include "../tests.h"

START_TEST(strerror_ok) {
#if defined(__APPLE__)
  for (int i = 0; i < 107; i++) {
    ck_assert_str_eq(s21_strerror(i), strerror(i));
  }
#elif defined(__linux__)
  for (int i = 0; i < 134; i++) {
    ck_assert_str_eq(s21_strerror(i), strerror(i));
  }
#endif
}
END_TEST

START_TEST(strerror_ivalid1) {
#if defined(__APPLE__)
  ck_assert_str_eq(s21_strerror(200), strerror(200));

#elif defined(__linux__)
  ck_assert_str_eq(s21_strerror(200), strerror(200));
#endif
}
END_TEST

START_TEST(strerror_ivalid2) {
#if defined(__APPLE__)

  ck_assert_str_eq(s21_strerror(-5), strerror(-5));

#elif defined(__linux__)

  ck_assert_str_eq(s21_strerror(-5), strerror(-5));

#endif
}
END_TEST

Suite *strerror_s(void) {
  Suite *s = suite_create("strerror_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strerror_ok);
  tcase_add_test(tc, strerror_ivalid2);
  tcase_add_test(tc, strerror_ivalid1);
  suite_add_tcase(s, tc);
  return s;
}