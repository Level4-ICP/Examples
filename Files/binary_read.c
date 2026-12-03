/*
 * Note you need to run binary_write.c first to create data.bin
*/

#include <stdio.h>

typedef struct
{
  int id;
  float score;
} Record;

int main(void)
{
  FILE *file = fopen("data.bin", "rb");
  if (file == NULL)
  {
    printf("Could not open data.bin for reading\n");
    return 1;
  }

  int count = 0;
  double average = 0.0;
  Record item = {0};

  if (fread(&count, sizeof(int), 1, file) == 1 &&
      fread(&average, sizeof(double), 1, file) == 1 &&
      fread(&item, sizeof(Record), 1, file) == 1)
  {
    printf("Count: %d\n", count);
    printf("Average: %.2f\n", average);
    printf("Record: id=%d, score=%.2f\n", item.id, item.score);
  }

  fclose(file);
  return 0;
}
