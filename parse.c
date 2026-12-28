#include "shell.h"
#include <string.h>

/**
 * split_line - split a line into words
 * @line: line to split (modified by strtok)
 *
 * Return: NULL terminated array of words pointing into line,
 * or NULL if malloc fails. The caller frees the array only.
 */
char **split_line(char *line)
{
	char **args;
	char *word;
	size_t i = 0;

	/* n characters hold at most n / 2 + 1 words, plus the final NULL */
	args = malloc(sizeof(*args) * (str_len(line) / 2 + 2));
	if (args == NULL)
		return (NULL);

	word = strtok(line, DELIMS);
	while (word != NULL)
	{
		args[i++] = word;
		word = strtok(NULL, DELIMS);
	}
	args[i] = NULL;
	return (args);
}
