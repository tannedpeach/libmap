#pragma once

#include <map_internal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_INITIAL_BUCKETS 10

typedef struct {
  map_element_t **buckets;
  int32_t num_buckets;
  int32_t num_entries;
  float max_load_factor; // Set this to 2.0
  float min_load_factor; // Set this to max_load_factor/4.
  float grow_factor;     // Grow num_buckets by 2.0x on resize.
  float shrink_factor;   // Shrink num_buckets by 0.5x on resize.

  // User provided functions.
  void *(*usr_key_clone)(void *key);
  void *(*usr_value_clone)(void *value);
  uint64_t (*usr_hash)(void *key);
  char *(*usr_print)(void *key, void *data);
  int32_t (*usr_compare)(void *key1, void *key2);
  void (*usr_free_key)(void *key);
  void (*usr_free_value)(void *value);
} map_t;

// max load: maximum avg number of elements per bucket
// min load: maximum avg number of elements per bucket
// grow factor: (number of entries) / (number of buckets)

typedef struct {
  int32_t current_bucket;         // Which bucket index we're on.
  map_element_t *current_element; // Which element in the chain.
} map_iterator_t;

enum map_error_t {
  MAP_OK = 0,          // Operation succeeded
  MAP_ERR_NO_MEM,      // Memory allocation failed
  MAP_ERR_NOT_FOUND,   // Requested key not found
  MAP_ERR_INVALID_ARG, // One or more arguments were invalid
  MAP_ERR_OVERFLOW,    // For example, table too large to resize
  MAP_ERR_END_OF_MAP,
  MAP_ERR_UNKNOWN // Catch-all for other errors
};

// Example functions to show file structure, can remove these later.
map_error_t say_hello(void);
map_error_t sum_till(int n, int *sum);

// Error reporting function.
void map_log_error(map_error_t err, const char *message);

// Create a new map instance, registering all the user functions and
// setting default values for factors.
map_error_t map_create(map_t **p_map_handle, void *(*usr_key_clone)(void *key),
                       void *(*usr_value_clone)(void *value),
                       uint64_t (*usr_hash)(void *key),
                       char *(*usr_print)(void *key, void *data),
                       int32_t (*usr_compare)(void *key1, void *key2),
                       void (*usr_free_key)(void *key),
                       void (*usr_free_value)(void *value));

// Allow the user to configure factors. Ensure that the factors make sense,
// ex. the grow factor must be >1.
map_error_t map_configure(map_t *map, float max_load_factor,
                          float min_load_factor, float grow_factor,
                          float shrink_factor);

// Insert a (key, value) pair into the map.
// Hash the key, find the right bucket, insert the key, value pair.
// Be careful: what if the key is already in the map?
// Check load factor and resize if necessary.
map_error_t map_insert(map_t *map, void *key, void *value);

// Retrieve value based on a key from the map.
map_error_t map_get(const map_t *map, void *key, void **out_value);

// Remove a (key, value) pair from the map.
// Check load factor and resize if necessary.
map_error_t map_remove(map_t *map, void *key);

// Destroy the map, making sure you set the user's map pointer to NULL to
// avoid a dangling pointer.
map_error_t map_destroy(map_t **p_map_handle);

//--------
// Map iterators.
// Iterators allow users to go through the map element-by-element on their
// own. For example, consider a user that wants to collect all the map
// values into a separate structure. Or another user that wants to multiply
// all map values by 10.

// Initialize the iterator to the first valid map element. Handle the empty
// map edge case.
map_error_t map_iter_start(const map_t *map, map_iterator_t *iter);

// Return the (key, value) pair at the current iterator location, then
// advance the iterator. Reason about whether to return copies of the
// key/value, or to return the internal pointers to the key/value.
map_error_t map_iter_next(const map_t *map, map_iterator_t *iter,
                          void **out_key, void **out_value);
//--------

// Pretty printing.
map_error_t map_print(const map_t *map);
