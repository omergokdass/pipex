/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ogokdas <ogokdas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 16:34:05 by ogokdas           #+#    #+#             */
/*   Updated: 2025/10/08 16:35:44 by ogokdas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	handle_exec_error(char **av, char *path, int code)
{
	if (path)
		free(path);
	if (av)
		free_strs(av);
	exit(code);
}

static void	print_cmd_not_found(char *cmd, char **av)
{
	write(2, "pipex: ", 7);
	if (cmd)
		write(2, cmd, ft_strlen(cmd));
	write(2, ": command not found\n", 19);
	handle_exec_error(av, NULL, 127);
}

static void	exec_cmd(char *cmd_str, char **envp)
{
	char	**av;
	char	*path;

	av = ft_split(cmd_str, ' ');
	if (!av || !av[0])
	{
		write(2, "pipex: command not found\n", 24);
		handle_exec_error(av, NULL, 127);
	}
	path = find_command(av[0], envp);
	if (!path)
		print_cmd_not_found(av[0], av);
	if (execve(path, av, envp) == -1)
	{
		if (access(path, X_OK) == -1)
		{
			perror(av[0]);
			handle_exec_error(av, path, 126);
		}
		perror(av[0]);
		handle_exec_error(av, path, 1);
	}
}

void	child_first(char **argv, char **envp, int fd[2])
{
	int	infile;

	infile = open(argv[1], O_RDONLY);
	if (infile < 0)
	{
		perror(argv[1]);
		exit(1);
	}
	if (dup2(infile, STDIN_FILENO) == -1)
		perror_exit("dup2 infile", 1);
	if (dup2(fd[1], STDOUT_FILENO) == -1)
		perror_exit("dup2 pipe write", 1);
	close(infile);
	close(fd[0]);
	close(fd[1]);
	exec_cmd(argv[2], envp);
}

void	child_second(char **argv, char **envp, int fd[2])
{
	int	outfile;

	outfile = open(argv[4], O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (outfile < 0)
		perror_exit(argv[4], 1);
	if (dup2(fd[0], STDIN_FILENO) == -1)
		perror_exit("dup2 pipe read", 1);
	if (dup2(outfile, STDOUT_FILENO) == -1)
		perror_exit("dup2 outfile", 1);
	close(outfile);
	close(fd[0]);
	close(fd[1]);
	exec_cmd(argv[3], envp);
}
