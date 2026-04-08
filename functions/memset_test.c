#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(memset_ok) {
  char str[30] = "          pomogite!!!";
  char *new_dest_21 = s21_memset(str, 'A', 10);
  char *new_dest = memset(str, 'A', 10);
  ck_assert_ptr_eq(new_dest_21, new_dest);
}
END_TEST

Suite *s21_memset_s(void) {
  Suite *s = suite_create("memset_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, memset_ok);
  suite_add_tcase(s, tc);
  return s;
}