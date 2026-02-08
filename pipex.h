/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sharteny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 15:57:32 by sharteny          #+#    #+#             */
/*   Updated: 2025/06/08 15:57:35 by sharteny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h> 
# include <stdio.h>
# include <sys/wait.h>
# include "libft/libft.h"

void	ft_close(void);
void	free_split(char **arr);
void	child1(char **argv, int pipefd[2], char **envp);
void	child2(char **argv, int pipefd[2], char **envp);
void	exec(char *cmd, char **env);
char	*get_path(char *cmd, char **envp);
int		ft_open(char *name, int n);
int		ft_norm_wait(pid_t pid1, pid_t pid2);

#endif
