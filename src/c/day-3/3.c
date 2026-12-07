#include <stdio.h>
#include <string.h>
/**
 * Step 1: construct an nxm matrix from the input
 * Step 2: Scan the matrix for squares by incrementing the edge of the square
 * Wrong solutions:
 * 841
 * 1076
 * 1354
 */

int main(void) {
  // HACK: very large to avoid restriction of rot
  const int MAX_COL = 1000;
  const int MAX_ROW = 1000; // Equal actual number of columns
  FILE *fp = fopen("./src/c/day-3/input/input-3", "r");
  char map[MAX_ROW][MAX_COL];
  int row = 0, col = 0;
  char s[MAX_COL];
  int sqCnt = 0;

  if (fp == NULL) {
    printf("Error: file not found");
    return 1;
  }

  while (fgets(s, sizeof s, fp) != NULL) {
    memcpy(map[row], s, sizeof s);
    row++;
  }

  for (row = 0; row < MAX_ROW; row++) {
    for (col = 0; col < MAX_COL - 2; col++) {
      if (map[row][col] == '#') {
        // edgLen must not extend out of the square
        // FIX: rotation size overly restricted for memory-efficient allocation
        // of matrix
        for (int edgLen = 1;
             edgLen < (MAX_ROW - row) && edgLen <= (MAX_COL - col); edgLen++) {
          // normal check
          for (int rot = 0; rot < edgLen; rot++) {
            int r_upR = row + rot;
            int c_upR = col + edgLen - rot;

            int r_lwR = row + edgLen;
            int c_lwR = col + edgLen - 2 * rot;

            int r_lwL = row + edgLen - rot;
            int c_lwL = col - rot;
            if (c_lwL >= 0) {
              char upperRight = map[r_upR][c_upR];
              char bottomRight = map[r_lwR][c_lwR];
              char bottomLeft = map[r_lwL][c_lwL];
              if (upperRight == '#' && bottomRight == '#' &&
                  bottomLeft == '#') {
                sqCnt++;
                printf(
                    "Square found:\n(%d,%d)\t\t(%d,%d)\n(%d,%d)\t\t(%d,%d)\n",
                    row, col, r_upR, c_upR, r_lwR, c_lwR, r_lwL, c_lwL);
              }
            }
          }
        }
      }
    }
  }

  printf("Total square count: %d", sqCnt);
  return 0;
}
