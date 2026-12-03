/*
 *
 * Note you need to run this before binary_read.c
 * to create a file for binary_read.c to read.
*/
#include <stdio.h>

typedef struct
{
  int id;
  float score;
} Record;

int main(void)
{
  FILE *file = fopen("data.bin", "wb");
  if (file == NULL)
  {
    printf("Could not open data.bin for writing\n");
    return 1;
  }

  int count = 5;
  double average = 73.5;
  Record item = {101, 88.25f};

  fwrite(&count, sizeof(int), 1, file);
  fwrite(&average, sizeof(double), 1, file);
  fwrite(&item, sizeof(Record), 1, file);

  fclose(file);
  return 0;
}