#include "pichoshell.h"

int main(void)
{
  char    ***cmdv = NULL;
  char    ***tmp;
  int     count = 0;
  FILE    *f;
  char    *line = NULL;
  size_t  n = 0;
  ssize_t len;

  f = fopen("commands.txt", "r");
  if (!f)
  {
      fprintf(stderr, "Unable to open commands.txt\n");
      return (1);
  }

  while ((len = getline(&line, &n, f)) != -1)
  {
      tmp = realloc(cmdv, (count + 2) * sizeof(char **));
      if (!tmp)
      {
          perror("realloc");

          for (int i = 0; i < count; i++)
              clean_words(cmdv[i]);
          free(cmdv);
          free(line);
          fclose(f);
          return (1);
      }

      cmdv = tmp;
      cmdv[count] = parse_command(line);
      if (!cmdv[count])
      {
          for (int i = 0; i < count; i++)
              clean_words(cmdv[i]);
          free(cmdv);
          free(line);
          fclose(f);
          return (1);
      }
      cmdv[count + 1] = NULL;

      count++;
  }

  free(line);
  fclose(f);

  picoshell(cmdv);
  for (int i = 0; i < count; i++)
      clean_words(cmdv[i]);
  free(cmdv);
}
