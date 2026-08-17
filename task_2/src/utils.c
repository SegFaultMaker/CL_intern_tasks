#include "mywhich.h"

char    *get_token(const char *str, size_t *pos, char delim)
{
  size_t  start;
  size_t  end;
  size_t  len;
  char    *token;

  if (str == NULL || pos == NULL)
      return (NULL);

  if (str[*pos] == '\0')
      return (NULL);

  start = *pos;
  end = start;

  while (str[end] != '\0' && str[end] != delim)
      end++;

  len = end - start;

  token = malloc(len + 1);
  if (token == NULL)
      return (NULL);

  memcpy(token, str + start, len);
  token[len] = '\0';

  if (str[end] == delim)
      *pos = end + 1;
  else
      *pos = end;

  return (token);
}

char *build_path(const char *dir, const char *program)
{
  size_t  dir_len;
  size_t  program_len;
  char    *fullpath;

  dir_len = strlen(dir);
  program_len = strlen(program);

  if (dir_len == 0)
      dir_len = 1;

  fullpath = malloc(dir_len + 1 + program_len + 1);
  if (fullpath == NULL)
      return (NULL);

  if (*dir == '\0')
      fullpath[0] = '.';
  else
      memcpy(fullpath, dir, dir_len);

  fullpath[dir_len] = '/';

  memcpy(
      fullpath + dir_len + 1,
      program,
      program_len
  );

  fullpath[dir_len + 1 + program_len] = '\0';

  return (fullpath);
}

int find_program(const char *path, const char *program)
{
  size_t  pos;
  char    *dir;
  char    *fullpath;

  pos = 0;

  while (1)
  {
      dir = get_token(path, &pos, ':');

      if (dir == NULL)
          break;

      fullpath = build_path(dir, program);
      free(dir);

      if (fullpath == NULL)
      {
          perror("malloc");
          return (1);
      }

      if (access(fullpath, F_OK) == 0)
      {
          printf("%s\n", fullpath);
          free(fullpath);
          return (0);
      }

      free(fullpath);
  }

  fprintf(stderr, "%s not found\n", program);
  return (1);
}
