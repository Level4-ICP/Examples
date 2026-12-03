#include <stdio.h>

#define MAX_LINE_LEN 256

int main(void)
{
  FILE *file = fopen("example.txt", "r");
  if (file == NULL)
  {
    printf("Could not open example.txt\n");
    return 1;
  }

  char line[MAX_LINE_LEN];

  bool eof = false;
  do
  {
    eof = fgets(line, sizeof(line), file);
  }while (!eof);

  while (fgets(line, sizeof(line), file) != NULL)
  {
    printf("%s", line);
  }

  fclose(file);
  return 0;
}