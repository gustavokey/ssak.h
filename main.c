#define SSAK_IMPLEMENTATION
#include "ssak.h"

// Parsing function code block.
int main(void)
{
  char *source   = NULL;
  char *function = NULL;

  source = string_file("ssak.h");

  printf("\n");

  {
    function = string_jump_over(source, "extern inline void string_pop_pro"); // @Note Skip declaration
    function = string_jump_to(function, "extern inline void string_pop_pro"); // @Note Go to definition
    function = string_slice("%.*s", function, "\n}");

    printf("0 : %s\n", function);
  }

  printf("\n..................................................................................\n\n");

  {
    function = string_jump_over(source, "extern inline char *string_jump_to");
    function = string_jump_to(function, "extern inline char *string_jump_to");
    function = string_slice("%.*s", function, "\n}");

    printf("1 : %s\n", function);
  }

  printf("\n..................................................................................\n\n");

  {
    function = string_jump_over(source, "extern inline char *string_rot13");
    function = string_jump_to(function, "extern inline char *string_rot13");
    function = string_slice("%.*s", function, "\n}");

    printf("2 : %s\n", function);
  }

  printf("\n");

  string_free();

  return 0;
}
