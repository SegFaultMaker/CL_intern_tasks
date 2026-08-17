#ifndef MYWHICH_H
# define MYWHICH_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

char    *get_token(const char *str, size_t *pos, char delim);
char    *build_path(const char *dir, const char *program);
int     find_program(const char *path, const char *program);

#endif
