#include "tests.h"

#include <check.h>

int main(void) {
  SRunner *sr = srunner_create(memcmp_s());  // 15
  srunner_add_suite(sr, memchr_s());         // 1
  srunner_add_suite(sr, memcpy_s());         // 2
  srunner_add_suite(sr, s21_memset_s());     // 3
  srunner_add_suite(sr, sscanf_s());         // 4
  srunner_add_suite(sr, strchr_s());         // 5
  srunner_add_suite(sr, strcspn_s());        // 6
  srunner_add_suite(sr, strerror_s());       // 7
  srunner_add_suite(sr, strlen_s());         // 8
  srunner_add_suite(sr, strncat_s());        // 9
  srunner_add_suite(sr, strncmp_s());        // 10
  srunner_add_suite(sr, strncpy_s());        // 11
  srunner_add_suite(sr, strpbrk_s());        // 12
  srunner_add_suite(sr, strrchr_s());        // 13
  srunner_add_suite(sr, strstr_s());         // 14
  srunner_add_suite(sr, strtok_s());         // 15

  srunner_add_suite(sr, to_upper_s());
  srunner_add_suite(sr, to_lower_s());
  srunner_add_suite(sr, insert_s());
  srunner_add_suite(sr, trim_s());

  srunner_add_suite(sr, sprintf_test());

  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failed == 0 ? 0 : 1;
}