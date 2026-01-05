#define SSAK_IMPLEMENTATION
#include "ssak.h"
#include <sys/time.h>

#define HUGE_STRING \
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World "\
"Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World Hello World"

typedef struct {
  struct timeval begin;
  struct timeval end;
} Timer;

inline extern void timer_begin(Timer *timer)
{
  struct timeval begin = {0};
  gettimeofday(&begin, NULL);
  timer->begin = begin;
}

inline extern void timer_end(Timer *timer)
{
  struct timeval end = {0};
  gettimeofday(&end, NULL);
  timer->end = end;
}

inline extern float timer_elapsed(Timer timer)
{
  return (timer.end.tv_sec - timer.begin.tv_sec) + 1e-6 * (timer.end.tv_usec - timer.begin.tv_usec);
}

float Test00(size_t size)
{
  Timer timer = {0};
  timer_begin(&timer);
  {
    for (size_t i = 0; i < size; ++i)
    {
      string_format("%s", HUGE_STRING);
    }
  }
  string_release();
  timer_end(&timer);
  return timer_elapsed(timer);
}

float Test01(size_t size)
{
  Timer timer = {0};
  timer_begin(&timer);
  {
    for (size_t i = 0; i < size; ++i)
    {
      string_format("%s", HUGE_STRING);
      string_pop();
    }
  }
  string_release();
  timer_end(&timer);
  return timer_elapsed(timer);
}

int main(void)
{
  printf("\n");

  printf("Test 00 .........................................................\n");
  printf("Time: Free all at once (100)     | %.6fs\n", Test00(100));
  printf("Time: Free all at once (1000)    | %.6fs\n", Test00(1000));
  printf("Time: Free all at once (10000)   | %.6fs\n", Test00(10000));
  printf("Time: Free all at once (100000)  | %.6fs\n", Test00(100000));
  printf("Time: Free all at once (1000000) | %.6fs\n", Test00(1000000));

  printf("\n");

  printf("Test 01 .........................................................\n");
  printf("Time: Pop after use    (100)     | %.6fs\n", Test01(100));
  printf("Time: Pop after use    (1000)    | %.6fs\n", Test01(1000));
  printf("Time: Pop after use    (10000)   | %.6fs\n", Test01(10000));
  printf("Time: Pop after use    (100000)  | %.6fs\n", Test01(100000));
  printf("Time: Pop after use    (1000000) | %.6fs\n", Test01(1000000));

  printf("\n");

  return 0;
}
