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

map_error_t map_configure(map_t *map, float max_load_factor,
                          float min_load_factor, float grow_factor,
                          float shrink_factor) {
  map_error_t err = MAP_OK;

  if (max_load_factor <= min_load_factor) {
    err = MAP_ERR_INVALID_ARG;
    map_log_error(
        err, "value of min_load_factor should be less than max_load_factor");
    return err;
  }
  if (grow_factor <= 1) {
    err = MAP_ERR_INVALID_ARG;
    map_log_error(err, "value of grow_factor below or equal to 1");
    return err;
  }
  if (shrink_factor >= 1) {
    err = MAP_ERR_INVALID_ARG;
    map_log_error(err, "value of shrink_factor greater or equal to 1");
    return err;
  }

  map->max_load_factor = max_load_factor;
  map->min_load_factor = min_load_factor;
  map->grow_factor = grow_factor;
  map->shrink_factor = shrink_factor;

  return err;
}

map_error_t map_create(map_t **p_map_handle, void *(*usr_key_clone)(void *key),
                       void *(*usr_value_clone)(void *value),
                       uint64_t (*usr_hash)(void *key),
                       char *(*usr_print)(void *key, void *data),
                       int32_t (*usr_compare)(void *key1, void *key2),
                       void (*usr_free_key)(void *key),
                       void (*usr_free_value)(void *value)) {

  // Allocate memory for map, and check for error in allocation.
  map_t *map = malloc(sizeof(map_t));
  if (map == NULL) {
    return MAP_ERR_NO_MEM;
  }

  // Allocate memory for buckets array, check for allocation errors, initialize
  // each entry to NULL.
  map->buckets = malloc(sizeof(map_element_t *) * NUM_INITIAL_BUCKETS);
  if (map->buckets == NULL) {
    return MAP_ERR_NO_MEM;
  }
  for (int i = 0; i < NUM_INITIAL_BUCKETS; i++) {
    map->buckets[i] = NULL; // *((*map).buckets + i) = NULL;
  }

  map->num_buckets = NUM_INITIAL_BUCKETS;
  map->num_entries = 0;
  map->max_load_factor = 2.0f;
  map->min_load_factor = 0.5f;
  map->grow_factor = 2.0f;
  map->shrink_factor = 0.5f;
  map->usr_key_clone = usr_key_clone;
  map->usr_value_clone = usr_value_clone;
  map->usr_hash = usr_hash;
  map->usr_print = usr_print;
  map->usr_compare = usr_compare;
  map->usr_free_key = usr_free_key;
  map->usr_free_value = usr_free_value;

  *p_map_handle = map;

  return MAP_OK;
}
