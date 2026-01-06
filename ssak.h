#ifndef SSAK_H_INCLUDE
#define SSAK_H_INCLUDE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>
#include <unistd.h>
#include <stdarg.h>

#define da_reserve(da, expected_capacity)                                         \
    do {                                                                          \
      if ((expected_capacity) > (da)->capacity)                                   \
      {                                                                           \
        if ((da)->capacity == 0)                                                  \
          (da)->capacity = 256;                                                   \
                                                                                  \
        while ((expected_capacity) > (da)->capacity)                              \
          (da)->capacity *= 2;                                                    \
                                                                                  \
        (da)->items = realloc((da)->items, (da)->capacity * sizeof(*(da)->items));\
        assert((da)->items != NULL && "You ran out of RAM!");                     \
      }                                                                           \
    } while (0)

#define da_append(da, item)               \
    do {                                  \
      da_reserve((da), (da)->count + 1);  \
      (da)->items[(da)->count++] = (item);\
    } while (0)

struct __InternalDAStrings {
  char **items;
  size_t count;
  size_t capacity;
};

static struct __InternalDAStrings ____internal_formated_strings_buffer = {0};
static size_t ____internal_memory_alloc_count = 0;
static size_t ____internal_memory_freed_count = 0;

extern inline char*  string_vformat(const char *format, va_list args);
extern inline char*  string_format(const char *format, ...);
extern inline char*  string_file(const char *path);
struct string_slice_options { bool trim; };
#define string_slice(format, string, delimiter, ...) _string_slice((format),(string),(delimiter),(struct string_slice_options){__VA_ARGS__})
extern inline char*  _string_slice(const char *format, const char *string, const char *delimiter, struct string_slice_options opts);
extern inline char*  string_jump_to(char *string, const char *go);
extern inline char*  string_jump_over(char *string, const char *go);
extern inline int    string_count_substring(char *data, const char *find);
extern inline char*  string_replace_posisiton(char *result, char *data, const char *find, const char *replace, int position);
extern inline char*  string_replace_all(char *data, const char *find, const char *replace);
extern inline char*  string_scratch(size_t size);
extern inline char*  string_reverse(char *data);
extern inline char*  string_shift(char *data, int shift);
extern inline char*  string_remove(char *data, const char *pattern[]);
extern inline char*  string_rot13(char *decoded, size_t size);
extern inline void*  string_alloc(size_t bytes);
extern inline size_t string_get_count(void);
extern inline size_t string_get_capacity(void);
extern inline void   string_reset(void);
extern inline void   string_pop(void);
extern inline void   string_pop_pro(int count);
extern inline void   string_release(void);
extern inline void   string_free(void *ptr);
extern inline size_t string_memory_leaks(void);

#ifdef SSAK_IMPLEMENTATION
extern inline char *string_vformat(const char *format, va_list args)
{
  va_list args_copy = {0};
  char *result = NULL;
  int n = 0;

  va_copy(args_copy, args);
  n = vsnprintf(NULL, 0, format, args_copy);
  va_end(args_copy);

  if (n < 0) return NULL;

  result = (char*)string_alloc(sizeof(char)*(n + 1));
  da_append(&____internal_formated_strings_buffer, result);
  vsnprintf(result, n + 1, format, args);

  return result;
}

extern inline char *string_format(const char *format, ...)
{
  va_list args = {0};
  char *result = NULL;

  va_start(args, format);
  result = string_vformat(format, args);
  va_end(args);

  return result;
}

extern inline char *string_file(const char *path)
{
  FILE *f;
  char *content = NULL;
  long long int size = 0;

  f = fopen(path, "r");

  if (!f) return NULL;

  fseek(f, 0L, SEEK_END);
  size = ftell(f);
  rewind(f);

  content = (char *)string_alloc(sizeof(char) * (size + 1));
  fread(content, sizeof(char), size, f);
  da_append(&____internal_formated_strings_buffer, content);

  fclose(f);

  return content;
}

extern inline char* _string_slice(const char *format, const char *string, const char *delimiter, struct string_slice_options opts)
{
  char *slice = NULL;
  char *tail = NULL;

  tail = strstr(string, delimiter);

  if (!tail) return NULL;

  slice = string_format(format, 
                        opts.trim ? tail - string : tail - string + strlen(delimiter),
                        string);

  return slice;
}

extern inline char *string_jump_to(char *string, const char *go)
{
  char *to = NULL;

  return strstr(string, go);
}

extern inline char *string_jump_over(char *string, const char *go)
{
  char *to = NULL;

  to = strstr(string, go);

  if (!to) return NULL;

  return to + strlen(go);
}

extern inline int string_count_substring(char *data, const char *find)
{
  char* found  = NULL;
  int   result = 0;

  found = data;

  do {
    found = strstr(found, find);
    if (found) {++result; ++found;}
  } while (found);

  return result;
}

extern inline char *string_replace_posisiton(char *result, char *data, const char *find, const char *replace, int position)
{
  size_t size_data    = strlen(data);
  size_t size_find    = strlen(find);
  size_t size_replace = strlen(replace);
  char*  found        = NULL;
  int    count        = 0;
  size_t offset       = 0;

  count = string_count_substring(result, replace);
  offset = count * (size_replace - size_find);

  found = data;

  do {
    found = strstr(found, find);
    if (found) --position;
    if (position && found) ++found;
  } while (position && found);

  if (!found)
    return NULL;

  memcpy(result + (found - data) + offset, replace, size_replace);
  memcpy(result + (found - data) + offset + size_replace, data + (found - data) + size_find, strlen(found + size_find));

  return result + (found - data);
}

extern inline char *string_replace_all(char *data, const char *find, const char *replace)
{
  char *result       = NULL;
  char *found        = NULL;
  size_t size_result = 0;
  size_t size_data   = 0;
  size_t bytes       = 0;
  int count          = 0;

  count = string_count_substring(data, find);

  size_data = strlen(data);
  size_result = size_data + (strlen(replace) - strlen(find)) * count;
  bytes = size_result < size_data ? size_data : size_result;

  result = string_scratch(bytes + 1);
  memcpy(result, data, size_data);

  for (int i = 1; (found = string_replace_posisiton(result, data, find, replace, i)); ++i) {}

  //
  // @Note Trim nasty, smelly, garbage data at the end.
  //
  if (size_data > size_result) memset(result + size_result, 0, size_data - size_result);

  return result;
}

extern inline char *string_reverse(char *data)
{
  size_t size   = 0;
  size_t length = 0;

  size = strlen((const char*)data) - 1;
  length = size;

  for (size_t i = 0; i < length/2 + 1; ++i)
  {
    unsigned char c = data[i];
    data[i] = data[size];
    data[size] = c;
    size--;
  }

  return data;
}

extern inline char *string_shift(char *data, int shift)
{
  for (size_t i = 0; data[i]; ++i)
    data[i] = (data[i] + shift);

  return data;
}

extern inline char *string_remove(char *data, const char *pattern[])
{
  char *replaced = NULL;
  char *found = NULL;
  size_t size = 0;

  size = strlen(data);
  replaced = string_scratch(size + 1);

  for (int i = 0; pattern[i]; ++i)
  {
    memcpy(replaced, data, size + 1);
    size = strlen(data);

    do {
      found = strstr(replaced, pattern[i]);

      if (found) memset(found, '\b', strlen(pattern[i]));
    } while (found);

    for (size_t i = 0, j = 0; replaced[i]; ++i)
    {
      if (replaced[i] != '\b') data[j++] = replaced[i];
      if (!replaced[i + 1]) memset(data + j, 0, size - j);
    }
  }

  string_pop();

  return data;
}

extern inline char *string_replace(char *data, const char *pattern[])
{
  // Hello World. -> Goodbye World!

  return data;
}

// Source: https://hea-www.harvard.edu/~fine/Tech/rot13.html
extern inline char *string_rot13(char *decoded, size_t size)
{
  for (size_t i = 0; i < size; ++i)
    if ((decoded[i] >= 'A' && decoded[i] <= 'Z') || (decoded[i] >= 'a' && decoded[i] <= 'z'))
      decoded[i] = ~(~decoded[i])-1/(~(~decoded[i]|32)/13*2-11)*13;

  return decoded;
}

extern inline char *string_scratch(size_t size)
{
  char *string = NULL;

  string = (char*)string_alloc((size + 1)*sizeof(char));
  da_append(&____internal_formated_strings_buffer, string);

  return string;
}

extern inline void *string_alloc(size_t bytes)
{
  void *region = NULL;

  region = malloc(bytes);
  memset(region, 0, bytes);

  ____internal_memory_alloc_count++;

  return region;
}

extern inline size_t string_get_count(void)
{
  return ____internal_formated_strings_buffer.count;
}

extern inline size_t string_get_capacity(void)
{
  return ____internal_formated_strings_buffer.capacity;
}

extern inline void string_reset(void)
{
  for (size_t i = 0; i < ____internal_formated_strings_buffer.count; ++i)
    string_free(____internal_formated_strings_buffer.items[i]);

  ____internal_formated_strings_buffer.count = 0;
}

extern inline void string_pop(void)
{
  if (____internal_formated_strings_buffer.count)
  {
    ____internal_formated_strings_buffer.count -= 1;
    string_free(____internal_formated_strings_buffer.items[____internal_formated_strings_buffer.count]);
    ____internal_formated_strings_buffer.items[____internal_formated_strings_buffer.count] = NULL;
  }
}

extern inline void string_pop_pro(int count)
{
  while (count-- && ____internal_formated_strings_buffer.count)
  {
    ____internal_formated_strings_buffer.count -= 1;
    string_free(____internal_formated_strings_buffer.items[____internal_formated_strings_buffer.count]);
    ____internal_formated_strings_buffer.items[____internal_formated_strings_buffer.count] = NULL;
  }
}

extern inline void string_release(void)
{
  for (size_t i = 0; i < ____internal_formated_strings_buffer.count; ++i)
    string_free(____internal_formated_strings_buffer.items[i]);

  ____internal_formated_strings_buffer.items    = NULL;
  ____internal_formated_strings_buffer.count    = 0;
  ____internal_formated_strings_buffer.capacity = 0;
}

extern inline void string_free(void *ptr)
{
  free(ptr);
  ____internal_memory_freed_count++;
}

extern inline size_t string_memory_leaks(void)
{
  return ____internal_memory_alloc_count - ____internal_memory_alloc_count;
}
#endif // SSAK_IMPLEMENTATION
#endif // SSAK_H_INCLUDE
