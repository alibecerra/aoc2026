#include "ht.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 2500

void exit_nomem(void) {
  fprintf(stderr, "out of memory\n");
  exit(1);
}

int main(int argc, char **argv) {
  int first_num;
  int numbers[MAX_SIZE];
  int count = 0;

  ht *counts_ht = ht_create();
  if (counts_ht == NULL) {
    exit_nomem();
  }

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
  while (count < MAX_SIZE && fscanf(fp, "%d", &n) == 1) {
    numbers[count++] = n;

    char key[16];
    snprintf(key, sizeof key, "%d", n);

    int *pcount = ht_get(counts_ht, key);

    if (pcount != NULL) {
      (*pcount)++;
      continue;
    }

    pcount = malloc(sizeof *pcount);
    if (pcount == NULL) {
      exit_nomem();
    }
    *pcount = 1;

    if (ht_set(counts_ht, key, pcount) == NULL) {
      exit_nomem();
    }
  }

  if (fp != stdin) {
    fclose(fp);
  }

  hti it = ht_iterator(counts_ht);
  while (ht_next(&it)) {
    printf("%s %d \n", it.key, *(int *)it.value);
    free(it.value);
  }

  printf("%d\n", (int)ht_length(counts_ht));

  ht_destroy(counts_ht);

  /*
  printf("Read %d integers:\n", count);
  for (int i = 0; i < count; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n");
 */

  return 0;
}
