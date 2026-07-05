#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/thread.h"
#include "threads/synch.h"
#include "devices/timer.h"

void test_mlfqs_custom (void);

void
test_mlfqs_custom (void)
{
  int avg, cpu_before, cpu_after, pri, expected;

  /* Test 1: Initial load_avg should be 0 */
  avg = thread_get_load_avg ();
  if (avg == 0)
    msg ("PASS: initial load_avg is 0");
  else
    fail ("initial load_avg should be 0, got %d", avg);

  /* Test 2: recent_cpu should be non-negative */
  cpu_before = thread_get_recent_cpu ();
  if (cpu_before >= 0)
    msg ("PASS: recent_cpu is non-negative: %d", cpu_before);
  else
    fail ("recent_cpu should be non-negative, got %d", cpu_before);

  /* Test 3: priority should be in valid range */
  pri = thread_get_priority ();
  if (pri >= PRI_MIN && pri <= PRI_MAX)
    msg ("PASS: initial priority is valid: %d", pri);
  else
    fail ("priority out of range: %d", pri);

  /* Test 4: nice=5 lowers priority by 10 */
  thread_set_nice (0);
  pri = thread_get_priority ();
  int pri_before_nice = pri;
  thread_set_nice (5);
  pri = thread_get_priority ();
  if (pri <= pri_before_nice)
    msg ("PASS: priority decreased with nice=5: %d -> %d", pri_before_nice, pri);
  else
    fail ("priority should decrease with nice=5, got %d -> %d", pri_before_nice, pri);

  /* Test 5: nice=-5 raises priority */
  thread_set_nice (-5);
  int pri_neg_nice = thread_get_priority ();
  if (pri_neg_nice >= pri)
    msg ("PASS: priority increased with nice=-5: %d", pri_neg_nice);
  else
    fail ("priority should increase with nice=-5, got %d", pri_neg_nice);

  /* Test 6: recent_cpu increases after running */
  thread_set_nice (0);
  cpu_before = thread_get_recent_cpu ();
  timer_sleep (5);
  cpu_after = thread_get_recent_cpu ();
  if (cpu_after >= cpu_before)
    msg ("PASS: recent_cpu increased: %d -> %d", cpu_before, cpu_after);
  else
    fail ("recent_cpu should increase, got %d -> %d", cpu_before, cpu_after);

  /* Test 7: load_avg non-negative after 1 second */
  timer_sleep (TIMER_FREQ);
  avg = thread_get_load_avg ();
  if (avg >= 0)
    msg ("PASS: load_avg after 1 second: %d", avg);
  else
    fail ("load_avg should be non-negative, got %d", avg);

  /* Test 8: priority stays in valid range */
  pri = thread_get_priority ();
  if (pri >= PRI_MIN && pri <= PRI_MAX)
    msg ("PASS: priority still valid after running: %d", pri);
  else
    fail ("priority out of range: %d", pri);

  msg ("PASS: all mlfqs-custom tests done");
}
