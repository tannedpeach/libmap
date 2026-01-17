#include <map.h>
#include <map_internal.h>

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
  map->grow_factor = 2.5f;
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

map_error_t map_insert(map_t *map, void *key, void *value) {
  if (map == NULL || key == NULL || value == NULL) {
    return MAP_ERR_INVALID_ARG;
  }

  uint64_t hash_val = map->usr_hash(key);
  size_t index = hash_val % map->num_buckets;

  map_element_t *met = malloc(sizeof(map_element_t));
  if (met == NULL) {
    return MAP_ERR_NO_MEM;
  }

  met->_key = map->usr_key_clone(key);
  met->_value = map->usr_value_clone(value);
  met->_next = NULL;

  if (map->buckets[index] == NULL) {
    map->buckets[index] = met;
    map->num_entries++;
    if ((map->num_entries / map->num_buckets) > map->max_load_factor) {
      __map_resize(map, map->grow_factor);
    }
    return MAP_OK;
  }

  map_element_t *curr = map->buckets[index];
  map_element_t *prev = NULL;
  while (curr != NULL) {
    prev = curr;
    if (map->usr_compare(curr->_key, met->_key)) {
      map->usr_free_value(curr->_value);
      curr->_value = met->_value;
      free(met->_key);
      free(met);
      return MAP_OK;
    }
    curr = curr->_next;
  }
  prev->_next = met;
  map->num_entries++;

  if ((map->num_entries / map->num_buckets) > map->max_load_factor) {
    __map_resize(map, map->grow_factor);
  }

  return MAP_OK;
}

map_error_t map_print(const map_t *map) {
  if (map == NULL) {
    return MAP_ERR_INVALID_ARG;
  }

  for (int i = 0; i < map->num_buckets; i++) {
    for (map_element_t *j = map->buckets[i]; j != NULL; j = j->_next) {
      printf("%s in bucket %d\n", map->usr_print(j->_key, j->_value), i);
    }
  }

  return MAP_OK;
}

map_error_t map_get(const map_t *map, void *key, void **out_value) {
  if (map == NULL || key == NULL || out_value == NULL) {
    return MAP_ERR_INVALID_ARG;
  }

  uint64_t hash = map->usr_hash(key);
  size_t index = hash % map->num_buckets;

  map_element_t *curr = map->buckets[index];
  while (curr) {
    if (map->usr_compare(key, curr->_key)) {
      *out_value = curr->_value;
      return MAP_OK;
    }
    curr = curr->_next;
  }

  return MAP_ERR_NOT_FOUND;
}

map_error_t map_remove(map_t *map, void *key) {
  if (map == NULL || key == NULL) {
    return MAP_ERR_INVALID_ARG;
  }

  uint64_t hash = map->usr_hash(key);
  size_t index = hash % map->num_buckets;

  map_element_t *curr = map->buckets[index];
  map_element_t *temp = curr;

  // If first element of linked list contains key to remove
  if (map->usr_compare(key, curr->_key)) {
    map->buckets[index] = curr->_next;
    map->usr_free_key(curr->_key);
    map->usr_free_value(curr->_value);
    free(curr);
    map->num_entries--;
    if ((map->num_entries / map->num_buckets) < map->min_load_factor) {
      __map_resize(map, map->shrink_factor);
    }
    return MAP_OK;
  }

  while (curr) {
    temp = curr;
    curr = curr->_next;
    if (map->usr_compare(key, curr->_key)) {
      temp->_next = curr->_next;
      map->usr_free_key(curr->_key);
      map->usr_free_value(curr->_value);
      free(curr);
      map->num_entries--;
      if ((map->num_entries / map->num_buckets) < map->min_load_factor) {
        __map_resize(map, map->shrink_factor);
      }
      return MAP_OK;
    }
  }

  return MAP_ERR_NOT_FOUND;
}


map_error_t map_destroy(map_t **p_map_handle) {
  if (p_map_handle == NULL || *p_map_handle == NULL) {
    return MAP_ERR_INVALID_ARG;
  }

  map_t *map = *p_map_handle;
  for (int i = 0; i < map->num_buckets; i++) {
    map_element_t *curr = map->buckets[i];
    if (curr != NULL) {
      while (curr) {
        map_element_t *next = curr->_next;
        map->usr_free_key(curr->_key);
        map->usr_free_value(curr->_value);
        free(curr);
        curr = next;
      }
    }
  }

  free(map->buckets);

  *p_map_handle = NULL;
  free(map);

  return MAP_OK;
}
