/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ogokdas <ogokdas@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:57:04 by ogokdas           #+#    #+#             */
/*   Updated: 2025/10/07 21:26:12 by ogokdas          ###   ########.fr       */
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

static void	exec_cmd(char *cmd_str, char **envp)
{
	char	**av;
	char	*path;

	av = ft_split(cmd_str, ' ');
	if (!av || !av[0])
	{
		fprintf(stderr, "pipex: command not found\n");
		handle_exec_error(av, NULL, 127);
	}
	path = find_command(av[0], envp);
	if (!path)
	{
		fprintf(stderr, "pipex: %s: command not found\n", av[0]);
		handle_exec_error(av, NULL, 127);
	}
	execve(path, av, envp);
	if (errno == EACCES)
	{
		perror(av[0]);
		handle_exec_error(av, path, 126);
	}
	perror(av[0]);
	handle_exec_error(av, path, 1);
}

static void	child_first(char **argv, char **envp, int fd[2])
{
	int	infile;

	infile = open(argv[1], O_RDONLY);
	if (infile < 0)
	{
		perror(argv[1]);
		infile = open("/dev/null", O_RDONLY);
		if (infile < 0)
			perror_exit("open /dev/null", 1);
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

static void	child_second(char **argv, char **envp, int fd[2])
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

static int	run_pipex(char **argv, char **envp)
{
	int		fd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status;
	int		exit_code;

	if (pipe(fd) == -1)
		perror_exit("pipe", 1);
	pid1 = fork();
	if (pid1 < 0)
		perror_exit("fork", 1);
	if (pid1 == 0)
		child_first(argv, envp, fd);
	pid2 = fork();
	if (pid2 < 0)
		perror_exit("fork", 1);
	if (pid2 == 0)
		child_second(argv, envp, fd);
	close(fd[0]);
	close(fd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	exit_code = 0;
	if (WIFEXITED(status))
		exit_code = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		exit_code = 128 + WTERMSIG(status);
	return (exit_code);
}

int	main(int argc, char **argv, char **envp)
{
	if (argc != 5)
	{
		write(2, "Usage: ./pipex infile cmd1 cmd2 outfile\n", 40);
		return (1);
	}
	return (run_pipex(argv, envp));
}
