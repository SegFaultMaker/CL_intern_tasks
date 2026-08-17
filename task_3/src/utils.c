#include "pichoshell.h"

void  clean_words(char **words)
{
  if (words)
  {
    for (int i = 0; words[i]; i++)
      free(words[i]);
    free(words);
  }
}

char **parse_command(char *line)
{
    char **words = NULL;
    char *word;
    int count = 0;
    char **tmp;

    word = strtok(line, " \t\n\v\f\r");
    while (word != NULL)
    {
        tmp = realloc(words, (count + 2) * sizeof(char *));
        if (!tmp)
        {
            clean_words(words);
            perror("realloc");
            return (NULL);
        }
        words = tmp;

        words[count] = malloc(strlen(word) + 1);
        if (!words[count])
        {
            clean_words(words);
            perror("malloc");
            return (NULL);
        }

        strcpy(words[count], word);
        count++;

        words[count] = NULL;
        word = strtok(NULL, " \t\n\v\f\r");
    }

    return (words);
}

int	picoshell(char ***gv)
{
	int	prev_fd;
	int	fd[2];
	int	pid;
	int	i;

	prev_fd = -1;
	i = 0;

	while (gv[i])
	{
		if (gv[i + 1])
		{
			if (pipe(fd) == -1)
				return (-1);
		}

		pid = fork();
		if (pid == -1)
		{
			if (prev_fd != -1)
				close(prev_fd);
			if (gv[i + 1])
			{
				close(fd[0]);
				close(fd[1]);
			}
			return (-1);
		}

		if (pid == 0)
		{
			if (prev_fd != -1)
			{
				if (dup2(prev_fd, STDIN_FILENO) == -1)
					exit(1);
				close(prev_fd);
			}

			if (gv[i + 1])
			{
				if (dup2(fd[1], STDOUT_FILENO) == -1)
					exit(1);
				close(fd[0]);
				close(fd[1]);
			}

			execvp(gv[i][0], gv[i]);
			perror(gv[i][0]);
			exit(127);
		}

		if (prev_fd != -1)
			close(prev_fd);

		if (gv[i + 1])
		{
			close(fd[1]);
			prev_fd = fd[0];
		}
		else
			prev_fd = -1;
		i++;
	}

	if (prev_fd != -1)
		close(prev_fd);

	while (wait(NULL) > 0)
		;

	return (0);
}
