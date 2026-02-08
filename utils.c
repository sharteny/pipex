/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sharteny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 15:57:44 by sharteny          #+#    #+#             */
/*   Updated: 2025/06/08 15:57:47 by sharteny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_split(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

void	child1(char **argv, int pipefd[2], char **envp)
{
	int	fd;

	fd = ft_open(argv[1], 0);
	if (fd < 0)
	{
		perror(argv[1]);
		close(pipefd[0]);
		close(pipefd[1]);
		ft_close();
		exit(1);
	}
	dup2(fd, 0);
	dup2(pipefd[1], 1);
	close(pipefd[0]);
	close(fd);
	close(pipefd[1]);
	exec(argv[2], envp);
}

void	child2(char **argv, int pipefd[2], char **envp)
{
	int	fd;

	fd = ft_open(argv[4], 1);
	if (fd < 0)
	{
		perror(argv[4]);
		close(pipefd[0]);
		close(pipefd[1]);
		ft_close();
		exit(1);
	}
	dup2(fd, 1);
	dup2(pipefd[0], 0);
	close(pipefd[1]);
	close(fd);
	close(pipefd[0]);
	exec(argv[3], envp);
}

void	exec(char *cmd, char **env)
{
	char	**s_cmd;
	char	*path;

	if (!cmd || !*cmd)
	{
		ft_putstr_fd("pipex: command not found: ", 2);
		ft_close();
		exit(127);
	}
	s_cmd = ft_split(cmd, ' ');
	path = get_path(s_cmd[0], env);
	if (!path)
	{
		ft_putstr_fd("pipex: command not found: ", 2);
		free_split(s_cmd);
		ft_close();
		exit(127);
	}
	execve(path, s_cmd, env);
	perror("pipex");
	free(path);
	free_split(s_cmd);
	exit(1);
}

void	ft_close(void)
{
	close(0);
	close(1);
	close(2);
}
