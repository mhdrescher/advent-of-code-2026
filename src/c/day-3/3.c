#include <stdio.h>
#include <string.h>
/**
 * Step 1: construct an nxm matrix from the input
 * Step 2: Scan the matrix for squares by incrementing the edge of the square
 */
int main(void) {
  FILE *fp = fopen("./src/c/day-3/input/input-3", "r");
  char map[200][200];
  int row = 0, col = 0;
  char s[200];
  int sqCnt = 0;

  if (fp == NULL) {
    printf("Error: file not found");
    return 1;
  }

  while (fgets(s, sizeof s, fp) != NULL) {
    memcpy(map[row], s, sizeof s);
    row++;
  }

  // HACK: magic numbers
  for (int i = 0; i < 142; i++) {
    for (int j = 0; j < 142; j++) {
      if (map[i][j] == '#') {
        for (int edgLen = 1; edgLen < (142 - i) && edgLen < (142 - j);
             edgLen++) {
          if (map[i][j + edgLen] == '#' && map[i + edgLen][j] == '#' &&
              map[i + edgLen][j + edgLen] == '#')
            sqCnt++;
        }
      }
    }
  }

  printf("Total square count: %d", sqCnt);
  return 0;
}
