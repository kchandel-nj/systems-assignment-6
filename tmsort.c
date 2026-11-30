/** 
 * Threaded Merge Sort
 *
 * Modify this file to implement your multi-threaded version of merge sort. 
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <errno.h>

#include <assert.h>

#include <pthread.h>

#include "timing.h"

#define tty_printf(...) (isatty(1) && isatty(0) ? printf(__VA_ARGS__) : 0)

#ifndef SHUSH
#define log(...) (fprintf(stderr, __VA_ARGS__))
#else 
#define log(...)
#endif

/** The number of threads to be used for sorting. Default: 1 */
int thread_count = 1;

/**
 * Print the given array of longs, an element per line.
 */
void print_long_array(const long *array, int count) {
  for (int i = 0; i < count; ++i) {
    printf("%ld\n", array[i]);
  }
}

/**
 * Merge two slices of nums into the corresponding portion of target.
 */
void merge(long nums[], int from, int mid, int to, long target[]) {
  int left = from;
  int right = mid;

  int i = from;
  for (; i < to && left < mid && right < to; i++) {
    if (nums[left] <= nums[right]) {
      target[i] = nums[left];
      left++;
    }
    else {
      target[i] = nums[right];
      right++;
    }
  }
  if (left < mid) {
    memmove(&target[i], &nums[left], (mid - left) * sizeof(long));
  }
  else if (right < to) {
    memmove(&target[i], &nums[right], (to - right) * sizeof(long));
  }

}


/**
 * Arguments for one call of merge_sort_aux, bundled together so they can be
 * passed to a new thread through pthread_create's single void * argument.
 */
typedef struct sort_args {
  long *nums;        // source slice (gets overwritten)
  int from;          // first index of the slice (inclusive)
  int to;            // end of the slice (exclusive)
  long *target;      // array that receives the sorted slice
  int thread_budget; // max threads this call may use, counting itself
} sort_args_t;

void *merge_sort_thread(void *arg);

/**
 * Sort the given slice of nums into target, using at most thread_budget
 * threads (counting the calling thread).
 *
 * With a budget of 1 or less, this sorts sequentially. Otherwise, the left
 * half is sorted in a new thread with thread_budget / 2 threads, while the
 * calling thread sorts the right half with the rest of the budget. The two
 * halves touch disjoint index ranges in both arrays, so no locking is needed.
 *
 * Warning: nums gets overwritten.
 */
void merge_sort_aux(long nums[], int from, int to, long target[],
                    int thread_budget) {
  if (to - from <= 1) {
    return;
  }

  int mid = (from + to) / 2;

  if (thread_budget <= 1) {
    merge_sort_aux(target, from, mid, nums, 1);
    merge_sort_aux(target, mid, to, nums, 1);
  }
  else {
    // The left half's args live on this stack frame; that is safe because
    // we join the thread before this function returns.
    sort_args_t left = { target, from, mid, nums, thread_budget / 2 };
    pthread_t left_thread;
    int rc = pthread_create(&left_thread, NULL, merge_sort_thread, &left);
    assert(rc == 0);

    merge_sort_aux(target, mid, to, nums, thread_budget - thread_budget / 2);

    rc = pthread_join(left_thread, NULL);
    assert(rc == 0);
  }

  merge(nums, from, mid, to, target);
}

/**
 * Thread entry point: unpack a sort_args_t and sort the slice it describes.
 *
 * arg must point to a sort_args_t that stays valid until the thread is
 * joined. Always returns NULL.
 */
void *merge_sort_thread(void *arg) {
  sort_args_t *args = (sort_args_t *) arg;
  merge_sort_aux(args->nums, args->from, args->to, args->target,
                 args->thread_budget);
  return NULL;
}


/**
 * Sort the given array and return the sorted version, using at most
 * thread_count threads (including the calling thread).
 *
 * The result is malloc'd so it is the caller's responsibility to free it.
 *
 * Warning: The source array gets overwritten.
 */
long *merge_sort(long nums[], int count) {
  long *result = calloc(count, sizeof(long));
  assert(result != NULL);

  memmove(result, nums, count * sizeof(long));

  // Assumption: a missing or invalid MSORT_THREADS (0 or negative) means
  // "sort with a single thread".
  int budget = thread_count < 1 ? 1 : thread_count;
  merge_sort_aux(nums, 0, count, result, budget);

  return result;
}

/**
 * Based on command line arguments, allocate and populate an input and a 
 * helper array.
 *
 * Returns the number of elements in the array.
 */
int allocate_load_array(int argc, char **argv, long **array) {
  const char *path = argc > 1 ? argv[1] : "-";

  FILE *input = NULL;
  if (strcmp(path, "-") == 0) 
    input = stdin;
  else
    input = fopen(path, "r");

  if (input == NULL) {
    fprintf(stdin, "Error opening file %s: %s", path, strerror(errno));
    exit(1);
  }

  size_t count;
  assert(1 == fscanf(input, "%zu", &count));

  *array = calloc(count, sizeof(long));
  assert(*array != NULL);

  long element;
  size_t i = 0;
  while (i < count && fscanf(input, "%ld", &element) != EOF)  {
    (*array)[i++] = element;
  }

  log("Read %zu items\n", i);

  return count;
}

int main(int argc, char **argv) {
  stopwatch_t timer;

  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    fprintf(
        stderr, 
        "Usage: %s <filename>\n\n"
        "The first line of the file should be a count followed by that many lines containing\n"
        "a single decimal integer.\n",
        argv[0]);
    return 1;
  }


  // get the number of threads from the environment variable SORT_THREADS
  if (getenv("MSORT_THREADS") != NULL)
    thread_count = atoi(getenv("MSORT_THREADS"));

  log("Running with %d thread(s). Reading input.\n", thread_count);

  // Read the input
  start_timer(&timer);
  long *array = NULL;
  int count = allocate_load_array(argc, argv, &array);
  stop_timer(&timer);

  log("Array read in %f seconds, beginning sort.\n", 
      time_in_secs(&timer));
 
  // Sort the array
  start_timer(&timer);
  long *result = merge_sort(array, count);
  stop_timer(&timer);
  
  log("Sorting completed in %f seconds.\n", time_in_secs(&timer));

  // Print the result
  start_timer(&timer);
  print_long_array(result, count);
  stop_timer(&timer);
  
  log("Array printed in %f seconds.\n", time_in_secs(&timer));

  free(array);
  free(result);

  return 0;
}