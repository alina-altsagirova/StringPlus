#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(memchr_found) {
  ck_assert_ptr_eq(s21_memchr("hewo", 'w', 4), memchr("hewo", 'w', 4));
}
END_TEST

START_TEST(memchr_nfound) {
  ck_assert_ptr_eq(s21_memchr("hewo", 'x', 4), memchr("hewo", 'x', 4));
}
END_TEST

Suite *memchr_s(void) {
  Suite *s = suite_create("memchr_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, memchr_found);
  tcase_add_test(tc, memchr_nfound);
  suite_add_tcase(s, tc);
  return s;
}