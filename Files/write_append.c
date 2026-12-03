#include <stdio.h>

int main(void)
{
  // 1. Create or overwrite output.txt
  FILE *file = fopen("output.txt", "w");
  if (file == NULL)
  {
    printf("Could not open output.txt for writing\n");
    return 1;
  }

  fprintf(file, "Line 1: Starting fresh\n");
  fprintf(file, "Line 2: Second line\n");
  fclose(file);

  // 2. Append to the end of output.txt without losing earlier lines
  file = fopen("output.txt", "a");
  if (file == NULL)
  {
    printf("Could not open output.txt for appending\n");
    return 1;
  }

  fprintf(file, "Line 3: Added later\n");
  fclose(file);

  return 0;
}