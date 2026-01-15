#include <map.h>
#include <stdio.h>
#include <string.h>

void *my_key_clone(void *key) {
  int *clone = malloc(sizeof(int));
  *clone = *(int *)key;
  return (void *)clone;
}

void *my_value_clone(void *value) {
  char *str = value;
  int i = 0;
  while (str[i] != 0) {
    i++;
  }

  char *my_value = malloc(i + 1);
  for (int j = 0; j < i + 1; j++) {
    my_value[j] = str[j];
  }

  return (void *)my_value;
}

uint64_t hash(void *key) { return *(uint64_t *)key; }

char *print(void *key, void *data) {
  char *str = malloc(11 + 1 + strlen((char *)data) + 1);
  sprintf(str, "%11d %s", *(int *)key, (char *)data);
  return str;
}

int32_t compare(void *key1, void *key2) { return *(int *)key1 == *(int *)key2; }

void free_key(void *key) { free(key); }

void free_value(void *value) { free(value); }

int main(void) {
  map_t *map = NULL;
  map_error_t err = map_create(&map, &my_key_clone, &my_value_clone, &hash,
                               &print, &compare, &free_key, &free_value);
  if (err != MAP_OK) {
    return -1;
  }

  int key1 = 5;
  char value[] = "tanisha";
  if (map_insert(map, &key1, value) != MAP_OK) {
    return -1;
  }
  int key2 = 10;
  char value2[] = "aditya";
  if (map_insert(map, &key2, value2) != MAP_OK) {
    return -1;
  }

  map_print(map);
  printf("----done printing----\n");

  key2 = 10;
  char value3[] = "corolla sux";
  if (map_insert(map, &key2, value3) != MAP_OK) {
    return -1;
  }

  map_print(map);

  char *out_value = NULL;
  if (map_get(map, &key2, (void *)&out_value) != MAP_OK) {
    return -1;
  }
  printf("got value: %s", out_value);

  return 0;
}