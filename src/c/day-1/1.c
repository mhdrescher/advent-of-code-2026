#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
// https://adventofcode.com/2026/day/1
//
// Step 4 Find max_count
// Step 5 Multiply three most frequent values

int sort_function(const void *x, const void *y) {
  long a = *(long *)x;
  long b = *(long *)y;
  return (a > b) - (b > a);
}

void freqHMap(long *arr, size_t *hash, size_t len) {
  for (size_t i = 0; i < len; i++) {
    hash[arr[i]]++;
  }
}

size_t find_max_freq_idx(size_t *arr, size_t len) {
  size_t idx = 0;
  size_t max_count = 0;

  for (size_t i = 0; i < len; i++) {
    if (arr[i] > max_count) {
      max_count = arr[i];
      idx = i;
    }
  }

  return idx;
}

int main(void) {
  FILE *fp;
  char s[10];
  long inventory[1977]; // HACK: dynamically determine length
  size_t counter = 0;

  // Step 1 - get input from file
  fp = fopen("./src/c/day-1/input/1-input", "r");
  while (fgets(s, sizeof s, fp) != NULL) {
    // Step 2 - move input into one contiguous array and convert
    inventory[counter] = strtoul(s, NULL, 10);
    counter++;
  }

  // Step 3 - create frequence hashmap
  // NOTE: ids don't go beyond 999
  size_t hMap[1000] = {0};
  freqHMap(inventory, hMap, 1977);

  // Step 4 - find 3 highest values
  size_t res_arr[3] = {0};
  for (size_t i = 0; i < 3; i++) {
    size_t idx = find_max_freq_idx(hMap, 1000);
    res_arr[i] = idx;
    printf("Number: %zu\tFrequency:%zu\n", idx, hMap[idx]);
    hMap[idx] = 0;
  }

  printf("Code: %zu\n", res_arr[0] * res_arr[1] * res_arr[2]);

  fclose(fp);
}
