/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ogokdas <ogokdas@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:57:13 by ogokdas           #+#    #+#             */
/*   Updated: 2025/10/07 15:57:13 by ogokdas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <string.h>
# include "libft/libft.h"

void	perror_exit(const char *msg, int code);
void	free_strs(char **arr);
char	*find_command(char *cmd, char **envp);

void	child_first(char **argv, char **envp, int fd[2]);
void	child_second(char **argv, char **envp, int fd[2]);

int		run_pipex(char **argv, char **envp);

#endif
