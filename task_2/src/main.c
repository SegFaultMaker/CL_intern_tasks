#include "mywhich.h"

int main(int argc, char **argv)
{
  const char  *path;
  int         i;
  int         ret;
  
  if (argc < 2)
  {
    fprintf(
        stderr,
        "No arguments are provided\n"
        "Usage: %s <program name> [program name ...]\n",
        argv[0]
        );
    return (1);
  }

  path = getenv("PATH");

  if (path == NULL)
  {
    fprintf(stderr, "PATH variable is not found\n");
    return (1);
  }

  ret = 0;
  i = 1;

  while (i < argc)
  {
    if (find_program(path, argv[i]) != 0)
      ret = 1;
    i++;
  }

  return (ret);
}
