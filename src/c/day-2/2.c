/**
 * Riddle 1:
 *  {r, o, y, g, b, v}
 *
 *  2 cases:
 *  i) dest (d) > source (s)
 *      dist = idx(d) - idx(s)
 *  ii) dest (d) <= source(s)
 *      dist = length - (idx(s) - idx(d))
 *
 *  Plan:
 *  Step 1: Get index of char from fgetc
 *  Step 2: Add the index to a total_dist
 *
 *  Riddle 2:
 *
 *  Step 1: Get frequency of each instruction
 *  Step 2: Create a loop that replaces next instruction with the same letter
 *  or the letter one space to left if left over,
 *  two spaces to left if left over, etc.
 */
#include <stdio.h>

void find_idx(int *let, int *idx) {
  switch (*let) {
  case 'r':
    *idx = 0;
    break;
  case 'o':
    *idx = 1;
    break;
  case 'y':
    *idx = 2;
    break;
  case 'g':
    *idx = 3;
    break;
  case 'b':
    *idx = 4;
    break;
  case 'v':
    *idx = 5;
    break;
  }
};

size_t calc_dist(size_t src, size_t dest) {
  return dest > src ? dest - src : 6 - (src - dest);
};

int main(void) {
  FILE *fp = fopen("./src/c/day-2/input/2-input", "r");
  size_t total_dist = 0;
  size_t idx_src = 0;
  int dest; // char

  while ((dest = fgetc(fp)) != EOF && dest != '\n') {
    int idx_dest = 0;
    find_idx(&dest, &idx_dest);
    total_dist += calc_dist(idx_src, idx_dest);
    idx_src = idx_dest;
  }

  printf("Total distance: %zu", total_dist);
  fclose(fp);
}
