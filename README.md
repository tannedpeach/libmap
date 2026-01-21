# libmap

A generic hash map implementation in C with dynamic resizing and configurable load factors.

## Features

- Generic key-value storage using user-provided callbacks
- Separate chaining for collision resolution
- Automatic resizing based on configurable load factors
- Iterator support for map traversal
- Comprehensive error handling
- Type-agnostic design

## Building

Build the library and tests:

```bash
make
```

Clean build artifacts:

```bash
make clean
```

This produces:
- `build/libmap.a` - Static library
- `bin/test_*` - Test executables

## Usage

Users must provide seven callback functions when creating a map:

1. `usr_key_clone` - Clone a key
2. `usr_value_clone` - Clone a value
3. `usr_hash` - Hash function for keys
4. `usr_print` - Print key-value pairs
5. `usr_compare` - Compare two keys for equality
6. `usr_free_key` - Free a key
7. `usr_free_value` - Free a value

```c
map_t *map;
map_error_t err = map_create(&map, key_clone, value_clone, 
                             hash_fn, print_fn, compare_fn,
                             free_key, free_value);
```

## API

Core operations:
- `map_create()` - Create a new map
- `map_insert()` - Insert key-value pair
- `map_get()` - Retrieve value by key
- `map_remove()` - Remove key-value pair
- `map_destroy()` - Destroy map and free memory
- `map_iter_start()` / `map_iter_next()` - Iterate through entries

Configuration:
- `map_configure()` - Set load factors and resize behavior

## Testing

Run individual tests:

```bash
./bin/test_insert
./bin/test_get
./bin/test_resize
./bin/test_destroy
```

## License

See source files for details.
