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
# include <fcntl.h>
# include <stdio.h>
# include "libft.h"
# include <errno.h>
# include <sys/wait.h>
#include <string.h>

/* utils.c */
char	*find_command(char *cmd, char **envp);
void	free_strs(char **arr);
void	perror_exit(const char *msg, int code);

#endif
