#include "shell.h"

/**
 * get_env - find the value of an environment variable
 * @name: name of the variable
 *
 * Return: pointer to the value inside environ, or NULL if not set
 */
char *get_env(const char *name)
{
	size_t i, j;

	for (i = 0; environ[i] != NULL; i++)
	{
		for (j = 0; name[j] != '\0' && environ[i][j] == name[j]; j++)
			;
		if (name[j] == '\0' && environ[i][j] == '=')
			return (&environ[i][j + 1]);
	}
	return (NULL);
}

/**
 * search_path - look for an executable file in the PATH directories
 * @cmd: name of the command, without any slash
 *
 * Return: malloc'd full path, or NULL if not found
 */
char *search_path(const char *cmd)
{
	struct stat st;
	char *dir = get_env("PATH");
	char *full;
	size_t len;

	while (dir != NULL)
	{
		for (len = 0; dir[len] != '\0' && dir[len] != ':'; len++)
			;
		full = join_path(dir, len, cmd);
		if (full == NULL)
			return (NULL);
		if (stat(full, &st) == 0 && S_ISREG(st.st_mode) &&
		    access(full, X_OK) == 0)
			return (full);
		free(full);
		dir = dir[len] == ':' ? dir + len + 1 : NULL;
	}
	return (NULL);
}

/**
 * find_command - find the file to execute for a command
 * @cmd: first word of the line
 * @status: set to 127 (not found) or 126 (not executable) on failure
 *
 * Return: malloc'd path of the file, or NULL on failure
 */
char *find_command(const char *cmd, int *status)
{
	struct stat st;

	*status = 127;
	if (!has_slash(cmd))
		return (search_path(cmd));

	if (stat(cmd, &st) == -1)
	{
		if (errno == EACCES)
			*status = 126;
		return (NULL);
	}
	if (!S_ISREG(st.st_mode) || access(cmd, X_OK) == -1)
	{
		*status = 126;
		return (NULL);
	}
	return (join_path("", 0, cmd));
}
