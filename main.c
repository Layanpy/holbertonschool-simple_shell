#include "shell.h"

/**
 * handle_sigint - on Ctrl+C, start a new prompt instead of quitting
 * @sig: signal number (unused)
 */
void handle_sigint(int sig)
{
	ssize_t n;

	(void)sig;
	n = write(STDOUT_FILENO, "\n" PROMPT, sizeof("\n" PROMPT) - 1);
	(void)n;
}

/**
 * shell_loop - read, parse and execute lines until EOF or exit
 * @sh: shell state
 */
void shell_loop(shell_t *sh)
{
	size_t size = 0;
	int stop = 0;

	while (!stop)
	{
		if (sh->interactive)
		{
			printf(PROMPT);
			fflush(stdout);
		}
		if (getline(&sh->line, &size, stdin) == -1)
		{
			if (sh->interactive)
				printf("\n");
			break;
		}
		sh->line_no++;
		sh->args = split_line(sh->line);
		if (sh->args == NULL)
		{
			perror(sh->name);
			sh->status = 2;
			break;
		}
		if (sh->args[0] != NULL)
		{
			stop = run_builtin(sh);
			if (stop == -1)
			{
				execute(sh);
				stop = 0;
			}
		}
		free(sh->args);
		sh->args = NULL;
	}
}

/**
 * main - entry point of the simple shell
 * @argc: number of arguments (unused)
 * @argv: arguments; argv[0] is used in error messages
 *
 * Return: exit status of the last command
 */
int main(int argc, char **argv)
{
	shell_t sh;

	(void)argc;
	sh.name = argv[0];
	sh.line = NULL;
	sh.args = NULL;
	sh.line_no = 0;
	sh.status = 0;
	sh.interactive = isatty(STDIN_FILENO);

	if (sh.interactive)
		signal(SIGINT, handle_sigint);

	shell_loop(&sh);
	free(sh.line);
	return (sh.status);
}
