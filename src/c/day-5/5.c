#include <stdio.h>
#include <stdlib.h>
#include <string.h>
size_t remove_duplicates_sorted(int *values, size_t count) {
  size_t num_unique = 0;
  int prev = -1;
  int curr;
  int pos_next_write = 1;

  if (count)
    num_unique++;

  for (size_t i = 0; i < count; i++) {
    curr = *(values + i);

    if (curr != prev) {
      num_unique++;
      values[pos_next_write] = values[i];
      pos_next_write++;
    }

    prev = *(values + i);
  }

  return num_unique;
}

int sort(const void *a, const void *b) { return *(int *)a - *(int *)b; }

int multiply(int input, int factor) { return input * factor; };
int input(int input, int value) {
  char res[8];
  if (!input) {
    return value;
  } else {
    snprintf(res, 8, "%d\n", input);
    res[strlen(res) - 1] = '0' + value;
    return strtol(res, NULL, 10);
  }
}

int oct(int input) {
  char res[8];
  snprintf(res, 8, "%o\n", input);
  return strtol(res, NULL, 10);
}

int divide(int input) { return input / 2; };
int change_int(int input, int num_to_change) {
  char res[8];
  snprintf(res, 8, "%d\n", input);

  for (int i = 0; i < 8; i++) {
    if (res[i] == '0' + num_to_change)
      res[i] = '9';
  }

  return strtol(res, NULL, 10);
}

int bksp(int input) {
  if (input < 10)
    return 0;

  char res[8];
  snprintf(res, 8, "%d\n", input);
  res[strlen(res) - 2] = '\0';

  return strtol(res, NULL, 10);
}

/**
 * > 23_671
 */
int main(void) {
  // Step 1: Find all possible combinations (tripe loop)
  char ops[10] = {'\0', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i'};
  char possibilities[1000][3] = {0};
  int counter = 0;
  int results[1000] = {0};

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      for (int k = 0; k < 10; k++) {
        possibilities[counter][0] = ops[i];
        if (ops[i] == '\0') {
          counter++;
          break;
        }
        possibilities[counter][1] = ops[j];
        if (ops[j] == '\0') {
          counter++;
          break;
        }
        possibilities[counter][2] = ops[k];
        counter++;
      }
    }
  }

  // Step 2: Codify each operation
  // Step 3: Create array of results
  for (int i = 0; i < 1000; i++) {
    int res = 0;
    for (int op = 0; op < 3; op++) {
      switch (possibilities[i][op]) {
      case 'a':
        res = multiply(res, 8);
        break;
      case 'b':
        res = input(res, 8);
        break;
      case 'c':
        res = oct(res);
        break;
      case 'd':
        res = divide(res);
        break;
      case 'e':
        res = multiply(res, 9);
        break;
      case 'f':
        res = change_int(res, 1);
        break;
      case 'g':
        res = change_int(res, 0);
        break;
      case 'h':
        res = bksp(res);
        break;
      case 'i':
        res = input(res, 2);
        break;
      default:
        break;
      }
    }
    results[i] = res;
  }
  // Step 4: Find unique values and sum up
  qsort(results, 1000, sizeof(int), sort);

  int uniq_count = remove_duplicates_sorted(results, 1000);
  int sum = 0;
  for (int i = 0; i < uniq_count; i++) {
    sum += results[i];
  }

  printf("Sum: %d\n", sum);

  return 0;
}
