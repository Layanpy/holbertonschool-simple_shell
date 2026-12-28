#include "shell.h"

/**
 * print_error - print an error the same way sh does
 * @sh: shell state
 * @status: 126 for permission denied, 127 for not found
 */
void print_error(shell_t *sh, int status)
{
	fprintf(stderr, "%s: %lu: %s: %s\n", sh->name, sh->line_no,
		sh->args[0],
		status == 126 ? "Permission denied" : "not found");
}

/**
 * launch - replace the child process with the command
 * @sh: shell state
 * @path: path of the file to execute
 *
 * Description: only returns to the system, never to the caller.
 */
void launch(shell_t *sh, char *path)
{
	int status = 126;

	if (sh->interactive)
		signal(SIGINT, SIG_DFL);

	execve(path, sh->args, environ);

	/* execve only returns if it failed */
	if (errno == ENOENT)
		status = 127;
	if (errno == ENOENT || errno == EACCES)
		print_error(sh, status);
	else
		perror(sh->name);
	free(path);
	free(sh->args);
	free(sh->line);
	_exit(status);
}

/**
 * execute - run an external command and wait for it
 * @sh: shell state; status is updated
 */
void execute(shell_t *sh)
{
	char *path;
	pid_t pid;
	int wstatus = 0;

	path = find_command(sh->args[0], &sh->status);
	if (path == NULL)
	{
		print_error(sh, sh->status);
		return;
	}
	if (sh->interactive)
		signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == 0)
		launch(sh, path);
	if (pid == -1 || waitpid(pid, &wstatus, 0) == -1)
	{
		perror(sh->name);
		sh->status = 2;
	}
	else if (WIFEXITED(wstatus))
		sh->status = WEXITSTATUS(wstatus);
	else if (WIFSIGNALED(wstatus))
	{
		sh->status = 128 + WTERMSIG(wstatus);
		if (sh->interactive)
			printf("\n");
	}
	if (sh->interactive)
		signal(SIGINT, handle_sigint);
	free(path);
}
