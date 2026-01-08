// Test program for say_hello. Calls say_hello, returns 0 if
// it executed correctly, otherwise returns -1.
// This program is a demo of how error checking will work for
// this project.

#include <map.h>

int main(void) {
  map_error_t err = say_hello();
  if (err != MAP_OK) {
    return -1;
  }
  return 0;
}
