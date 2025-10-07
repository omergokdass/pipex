/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ogokdas <ogokdas@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 17:04:28 by ogokdas           #+#    #+#             */
/*   Updated: 2025/10/07 20:16:06 by ogokdas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	perror_exit(const char *msg, int code)
{
	if (msg)
		perror(msg);
	exit(code);
}

void	free_strs(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

static char	*get_path_env(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (!strncmp(envp[i], "PATH=", 5))
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

static char	*join_path(const char *dir, const char *cmd)
{
	size_t	len;
	char	*full;

	len = strlen(dir) + strlen(cmd) + 2;
	full = malloc(len);
	if (!full)
		return (NULL);
	snprintf(full, len, "%s/%s", dir, cmd);
	return (full);
}

char	*find_command(char *cmd, char **envp)
{
	char	*path_env;
	char	**dirs;
	char	*full;
	int		i;

	path_env = get_path_env(envp);
	if (!path_env)
		return (NULL);
	dirs = ft_split(path_env, ':');
	if (!dirs)
		return (NULL);
	full = NULL;
	i = 0;
	while (dirs[i])
	{
		full = join_path(dirs[i], cmd);
		if (full && access(full, X_OK) == 0)
			break ;
		free(full);
		full = NULL;
		i++;
	}
	free_strs(dirs);
	return (full);
}
