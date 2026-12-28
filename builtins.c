#include "shell.h"

/**
 * run_builtin - run the command if it is a builtin (exit or env)
 * @sh: shell state
 *
 * Return: 1 if the shell must exit, 0 if a builtin was run,
 * -1 if the command is not a builtin
 */
int run_builtin(shell_t *sh)
{
	size_t i;

	if (str_cmp(sh->args[0], "exit") == 0)
		return (1);

	/* env with arguments is left to the real env program */
	if (str_cmp(sh->args[0], "env") == 0 && sh->args[1] == NULL)
	{
		for (i = 0; environ[i] != NULL; i++)
			printf("%s\n", environ[i]);
		fflush(stdout);
		sh->status = 0;
		return (0);
	}
	return (-1);
}
