
#include <stdio.h>

void find_idx(int *ltr, int *idx) {
  switch (*ltr) {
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

int calc_tot_instr_dist(FILE *instr_file) {
  int total_dist = 0;
  int idx_src = 0;
  int dest; // char

  while ((dest = fgetc(instr_file)) != EOF && dest != '\n') {
    int idx_dest = 0;
    find_idx(&dest, &idx_dest);
    total_dist += calc_dist(idx_src, idx_dest);
    idx_src = idx_dest;
  }

  return total_dist;
}

void freqHMap(FILE *fp, int *hMap) {
  int ltr;
  while ((ltr = fgetc(fp)) != EOF && ltr != '\n') {
    int idx = 0;
    find_idx(&ltr, &idx);
    hMap[idx]++;
  }
}

int calc_max_possible_dist(int *hMap, int length) {
  int dist = 0;
  int locs_skipped = 0;
  for (int i = (length - 1); i >= 0; i--) {
    if (hMap[i] == 0) {
      locs_skipped++;
    }
    if (i == 0 && hMap[i] > 0) {
      dist += hMap[i] * length;
    }
    if (i > 0 && hMap[i] > 0) {
      // Unless it is the first and last waypoint,
      // then the optimum next option after having used up all
      // same waypoints is to travel length - 1 units to the waypoint
      // at one lower index.
      dist += (hMap[i] - 1) * length + (length - 1 - locs_skipped);
    }
    locs_skipped = 0;
  }

  return dist;
}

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
 *  Step 2: Insight to be made: Given that the startpoint is always 'r'
 *  it should always be all 'r's at the beginning, then 'v', 'b' and so on.
 */
int main(void) {
  // Riddle 1
  FILE *fp = fopen("./src/c/day-2/input/2-input", "r");
  printf("Total distance: %d\n", calc_tot_instr_dist(fp));

  // Riddle 2
  rewind(fp);
  int hMap[6] = {0};
  freqHMap(fp, hMap);
  printf("Max total distance: %d\n", calc_max_possible_dist(hMap, 6));

  fclose(fp);
}
