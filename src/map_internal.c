#include <map.h>
#include <map_internal.h>

// Convert error enum to string. C doesn't have reflection,
// making approaches like this necessary.
const char *__map_error_str(map_error_t err) {
  switch (err) {
  case MAP_OK:
    return "MAP_OK";
  case MAP_ERR_NO_MEM:
    return "MAP_ERR_NO_MEM";
  case MAP_ERR_NOT_FOUND:
    return "MAP_ERR_NOT_FOUND";
  case MAP_ERR_INVALID_ARG:
    return "MAP_ERR_INVALID_ARG";
  case MAP_ERR_OVERFLOW:
    return "MAP_ERR_OVERFLOW";
  case MAP_ERR_END_OF_MAP:
    return "MAP_ERR_END_OF_MAP";
  default:
    return "MAP_ERR_UNKNOWN";
  }
}

map_error_t __map_resize(map_t *map) {
  if (map == NULL) {
    return MAP_ERR_INVALID_ARG;
  }

  int old_num_buckets = map->num_buckets;
  map->num_buckets = (int32_t)(map->num_buckets * map->grow_factor);

  map_element_t **buckets_resized =
      malloc(sizeof(map_element_t *) * map->num_buckets);
  if (buckets_resized == NULL) {
    return MAP_ERR_NO_MEM;
  }

  for (int i = 0; i < map->num_buckets; i++) {
    buckets_resized[i] = NULL;
  }

  map_element_t *curr = NULL;
  map_element_t *temp = NULL;
  map_element_t *old_next = NULL;
  for (int i = 0; i < old_num_buckets; i++) {
    printf("here");
    curr = map->buckets[i];
    while (curr) {
      
      int index = map->usr_hash(curr->_key) % map->num_buckets;

      if (buckets_resized[index] == NULL) {
        buckets_resized[index] = curr;
        buckets_resized[index]->_next = NULL;
      } else {
        temp = buckets_resized[index];
        buckets_resized[index] = curr;
        buckets_resized[index]->_next = temp;
      }
      curr = curr->_next;
    }
  }

  free(map->buckets);
  map->buckets = buckets_resized;

  return MAP_OK;
}