#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
/**
 * Step 1: determine first char that is a letter, i.e. not '?'
 * Step 2: Check with increasing step size if two different letters can be found
 */

// > 5290
// < 8548
// != 8107
// != 7971
int vld_ltr(char s) { return (s >= 'a') * (s <= 'z'); }
size_t is_valid_substr(char *sub_str, size_t length) {
  int i = 0;
  char first_ltr = '?';
  while (i < length) {
    if (vld_ltr(sub_str[i])) {
      if (vld_ltr(first_ltr)) {
        if (sub_str[i] != first_ltr) {
          return 0;
        }
      } else {
        first_ltr = sub_str[i];
      }
    }
    i++;
  }
  return 1;
}

size_t roundup(float f) {
  int res = (int)roundf(f + 0.5);
  return res;
}

int main(void) {
  int inst_counter = 0;
  FILE *fp = fopen("./src/c/day-4/input/input-4", "r");
  if (!fp) {
    printf("Error: couldn't open file");
  }
  char s[20];
  while (fgets(s, sizeof s, fp) != NULL) {
    int max_length = strlen(s) - 1;

    int done_flag = 0;
    int make_new_arr_flag = 0;

    size_t row = max_length;
    size_t col = 1;

    while (!done_flag) {
      if (make_new_arr_flag) {
        col += 1;
        // HACK: does this cause the problem?
        row = max_length % col != 0 ? max_length / col + 1 : max_length / col;
        make_new_arr_flag = 0;
      }

      for (size_t j = 0; j < col; j++) {
        if (make_new_arr_flag)
          break;

        char substring[20];
        // Build substring from chars in column
        for (size_t i = 0; i < row; i++) {
          substring[i] = s[i * col + j];
          if (i * col + j > 20) {
            printf("%zu\n", i);
          }
        }

        if (!is_valid_substr(substring, row))
          make_new_arr_flag = 1;
      }
      // If loop is exited without having flagged a new array construction, then
      // optimum is found
      if (!make_new_arr_flag)
        done_flag = 1;
    }

    printf("Min instructions for %s%zu\n", s, col);
    inst_counter += col;
    memset(s, 0, 20);
  }
  fclose(fp);
  printf("\nTotal minimal instructions: %d\n", inst_counter);
}
