/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sharteny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 15:57:21 by sharteny          #+#    #+#             */
/*   Updated: 2025/07/01 08:56:10 by sharteny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_open(char *name, int n)
{
	int	fd;

	if (n == 0)
		fd = open(name, O_RDONLY);
	else if (n == 1)
		fd = open(name, O_CREAT | O_WRONLY | O_TRUNC);
	else if (n < 0)
	{
		perror(name);
		return (0);
	}
	return (fd);
}

char	*get_path(char *cmd, char **envp)
{
	int		i;
	char	**paths;
	char	*fpath;
	char	*cpath;

	i = 0;
	if (access(cmd, X_OK) == 0)
		return (cmd);
	while (envp[i] && ft_strncmp(envp[i], "PATH=", 5) != 0)
		i++;
	paths = ft_split(envp[i] + 5, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		cpath = ft_strjoin(paths[i], "/");
		fpath = ft_strjoin(cpath, cmd);
		free(cpath);
		if (access (fpath, X_OK) == 0)
			return (free_split(paths), fpath);
		free(fpath);
		i++;
	}
	return (free_split(paths), NULL);
}

int	ft_norm_wait(pid_t pid1, pid_t pid2)
{
	int	status;

	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	return (status);
}

int	main(int argc, char *argv[], char **envp)
{
	int		pipefd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status;

	if (argc != 5)
	{
		write(2, "./pipex file1 cmd1 cmd2 file2\n", 30);
		exit(1);
	}
	if (pipe(pipefd) < 0)
	{
		perror("pipe:");
		exit(1);
	}
	pid1 = fork();
	if (pid1 == 0)
		child1(argv, pipefd, envp);
	pid2 = fork();
	if (pid2 == 0)
		child2(argv, pipefd, envp);
	close(pipefd[0]);
	close(pipefd[1]);
	status = ft_norm_wait(pid1, pid2);
	return (WEXITSTATUS(status));
}
