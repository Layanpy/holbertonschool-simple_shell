#include "shell.h"

/**
 * str_len - compute the length of a string
 * @s: string
 *
 * Return: number of characters before the null byte
 */
size_t str_len(const char *s)
{
	size_t n = 0;

	while (s[n] != '\0')
		n++;
	return (n);
}

/**
 * str_cmp - compare two strings
 * @a: first string
 * @b: second string
 *
 * Return: 0 if they are equal, another value otherwise
 */
int str_cmp(const char *a, const char *b)
{
	while (*a != '\0' && *a == *b)
	{
		a++;
		b++;
	}
	return (*a - *b);
}

/**
 * has_slash - check if a string contains a slash
 * @s: string
 *
 * Return: 1 if it does, 0 otherwise
 */
int has_slash(const char *s)
{
	while (*s != '\0')
	{
		if (*s == '/')
			return (1);
		s++;
	}
	return (0);
}

/**
 * join_path - build "dir/cmd", or a copy of cmd if dir is empty
 * @dir: directory, not necessarily null terminated
 * @dir_len: length of dir
 * @cmd: name of the command
 *
 * Return: malloc'd string, or NULL if malloc fails
 */
char *join_path(const char *dir, size_t dir_len, const char *cmd)
{
	size_t i, n = 0;
	char *full;

	full = malloc(dir_len + str_len(cmd) + 2);
	if (full == NULL)
		return (NULL);
	for (i = 0; i < dir_len; i++)
		full[n++] = dir[i];
	if (dir_len > 0)
		full[n++] = '/';
	for (i = 0; cmd[i] != '\0'; i++)
		full[n++] = cmd[i];
	full[n] = '\0';
	return (full);
}
