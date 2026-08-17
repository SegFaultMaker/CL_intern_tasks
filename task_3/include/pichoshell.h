#ifndef PICHOSHELL_H
# define PICHOSHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/wait.h>

void  clean_words(char **words);
char  **parse_command(char *line);
int   picoshell(char ***gv);

#endif
