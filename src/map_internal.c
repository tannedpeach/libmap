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

// Hint: a resize function likely goes here.
