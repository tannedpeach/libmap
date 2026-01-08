#include <map.h>
#include <map_internal.h>

// Example functions to show file structure and error handling.
map_error_t say_hello(void) {
  printf("Hello world!\n");
  return MAP_OK;
}

// Since we're using the return value of the function for errors,
// the actual return value (sum) is passed by reference.
map_error_t sum_till(int n, int *sum) {
  map_error_t err = MAP_OK;
  if (n < 0) {
    err = MAP_ERR_INVALID_ARG;
    map_log_error(err, "value of n below zero");
    return err;
  }

  *sum = 0;
  for (int i = 0; i <= n; ++i) {
    *sum += i;
  }

  return err;
}

void map_log_error(map_error_t err, const char *message) {
  fprintf(stderr, "[libmap ERROR] %s: %s\n", __map_error_str(err), message);
}
