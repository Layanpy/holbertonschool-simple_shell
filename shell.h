#ifndef SHELL_H
#define SHELL_H

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define PROMPT "($) "
#define DELIMS " \t\n"

/**
 * struct shell_s - state of the running shell
 * @name: argv[0], used as a prefix in error messages
 * @line: last line read by getline
 * @args: words of the current line, NULL terminated
 * @line_no: number of lines read so far
 * @status: exit status of the last command
 * @interactive: 1 if stdin is a terminal, 0 otherwise
 */
typedef struct shell_s
{
	char *name;
	char *line;
	char **args;
	unsigned long line_no;
	int status;
	int interactive;
} shell_t;

extern char **environ;

/* main.c */
void handle_sigint(int sig);
void shell_loop(shell_t *sh);

/* parse.c */
char **split_line(char *line);

/* builtins.c */
int run_builtin(shell_t *sh);

/* path.c */
char *get_env(const char *name);
char *search_path(const char *cmd);
char *find_command(const char *cmd, int *status);

/* execute.c */
void print_error(shell_t *sh, int status);
void launch(shell_t *sh, char *path);
void execute(shell_t *sh);

/* strings.c */
size_t str_len(const char *s);
int str_cmp(const char *a, const char *b);
int has_slash(const char *s);
char *join_path(const char *dir, size_t dir_len, const char *cmd);

#endif /* SHELL_H */
