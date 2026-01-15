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

char *generate_string() {
  char character_set[] =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz1234567890";
  char *str = malloc(6);

  if (str) {
    for (int i = 0; i < 5; i++) {
      int index = rand() % strlen(character_set);
      str[i] = character_set[index];
    }
    str[5] = '\0';
  }

  return str;
}

int main(void) {
  map_t *map = NULL;
  map_error_t err = map_create(&map, &my_key_clone, &my_value_clone, &hash,
                               &print, &compare, &free_key, &free_value);
  if (err != MAP_OK) {
    return -1;
  }

  for (int i = 0; i < 200; i++) {
    int *key = malloc(sizeof(int));
    if (!key) {
      return -1;
    }
    *key = i;
    char *str = generate_string();
    err = map_insert(map, key, str);
    if (err != MAP_OK) {
      return -1;
    }
  }

  map_print(map);
  printf("num_entries = %d\nnum_buckets = %d\n", map->num_entries,
         map->num_buckets);

  //   char *out_value = NULL;
  //   if (map_get(map, &key2, (void *)&out_value) != MAP_OK) {
  //     return -1;
  //   }
  //   printf("got value: %s", out_value);

  return 0;
}