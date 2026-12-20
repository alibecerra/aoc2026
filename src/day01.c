#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 2500
#define ROW 6000
#define COLS 2

void exit_nomem(void) {
  fprintf(stderr, "out of memory\n");
  exit(1);
}

int contains(int arr[ROW][COLS], int size, int target) {
  for (int i = 0; i < size; i++) {
    if (arr[i][0] == target) {
      return i;
    }
  }
  return -1;
}

void clean_array(int arr[ROW][COLS], int size) {
  for (int i = 0; i < size; i++) {
    if (arr[i][1] == 0) {
      arr[i][1] = -1;
    }
  }
}

int compare_by_value(const void *a, const void *b) {
  const int *row_a = (const int *)a;
  const int *row_b = (const int *)b;

  if (row_a[1] < row_b[1])
    return -1;
  if (row_a[1] > row_b[1])
    return 1;
  return 0;
}

int main(int argc, char **argv) {
  int first_num;
  int numbers[MAX_SIZE];
  int count = 0;
  int ht_array[ROW][COLS];

  FILE *fp = argc > 1 ? fopen(argv[1], "r") : stdin;

  if (!fp) {
    perror("fopen-file");
    exit(EXIT_FAILURE);
  }

  if (fscanf(fp, "%d", &first_num) != 1) {
    fputs("error: invalid file format, integer not first.\n", stderr);
    exit(EXIT_FAILURE);
  }

  int n;
  int unique = 0;
  while (count < MAX_SIZE && fscanf(fp, "%d", &n) == 1) {
    int location = contains(ht_array, count, n);
    if (location != -1) {
      ht_array[location][1]++;
    } else {
      if (unique >= ROW)
        break;
      ht_array[unique][0] = n;
      ht_array[unique][1] = 1;
      unique++;
    }
    count++;
  }

  if (fp != stdin) {
    fclose(fp);
  }

  clean_array(ht_array, count);
  qsort(ht_array, count, sizeof(ht_array[0]), compare_by_value);
  for (int i = 0; i < count; i++) {
    if (ht_array[i][1] != -1) {
      printf("%d,%d\n", ht_array[i][0], ht_array[i][1]);
    }
  }

  int three_nums_mult = 1;
  int three_small_nums = 1;

  for (int i = count - 1; i > count - 4; i--) {
    three_nums_mult *= ht_array[i][0];
  }

  int small_counter = 0;
  for (int i = 0; i < count; i++) {
    if (ht_array[i][0] != 0) {
      three_small_nums *= ht_array[i][0];
      if (small_counter == 2) {
        printf("small nums is: %d\n", three_small_nums);
      }
      small_counter++;
    }
  }
  printf("three big is %d\n", three_nums_mult);

  return 0;
}
