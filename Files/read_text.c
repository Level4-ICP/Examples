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
  char *result;

  do
  {
    result = fgets(line, sizeof(line), file);
    if (result != NULL)
    {
      printf("%s", line);
    }
  } while (result != NULL);

 /*
  * you would more commonly see it expressed as below, using in-line calls
  while (fgets(line, sizeof(line), file) != NULL)
  {
    printf("%s", line);
  }
  */

  fclose(file);
  return 0;
}