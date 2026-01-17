// Header file for private structs and functions.
#pragma once

// Forward-declare the error type.
typedef enum map_error_t map_error_t;

typedef struct map_element {
  void *_key;
  void *_value;
  struct map_element *_next;
} map_element_t;

typedef struct map_t map_t;

const char* __map_error_str(map_error_t err);

map_error_t __map_resize(map_t *map, float resize_factor);
