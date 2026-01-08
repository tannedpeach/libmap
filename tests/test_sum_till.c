// Test program to show error handling and reporting.

#include <stdio.h>
#include <map.h>

int main(void) {
  int sum;
  map_error_t err;

  // Without checking return error code.
  sum_till(10, &sum);
  printf("Sum of [1..10] = %d\n", sum);

  // With checking return error code.
  err = sum_till(20, &sum);
  if (err != MAP_OK) {
    return 1;
  }
  printf("Sum of [1..20] = %d\n", sum);

  err = sum_till(-10, &sum);
  if (err != MAP_OK) {
    return 2;
  }

  // Should never reach here.
  return 0;
}
