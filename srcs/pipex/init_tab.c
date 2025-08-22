/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_tab.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 09:59:34 by kduroux           #+#    #+#             */
/*   Updated: 2024/08/30 19:50:57 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/pipex.h"
#include <unistd.h>

t_pipex	ft_init_pipex(int ac, char **av)
{
	t_pipex	tab;

	tab.infile_name = av[1];
	tab.in_fd = open(tab.infile_name, O_RDONLY);
	tab.is_invalid_infile = access(tab.infile_name, F_OK);
	if (tab.is_invalid_infile == -1)
		error_handling("doest exist infile");
	if (tab.in_fd == -1)
		error_handling("open infile");
	tab.outfile_name = av[ac - 1];
	tab.out_fd = open(tab.outfile_name, O_WRONLY | O_TRUNC | O_CREAT, 0664);
	tab.cmd_count = ac - 3;
	return (tab);
}

char	*find_path(char *cmd, char **envp)
{
	char	**paths;
	char	*path;
	int		i;
	char	*part_path;

	i = 0;
	if (access(cmd, F_OK) == 0)
		return (cmd);
	while (ft_strnstr(envp[i], "PATH", 4) == 0)
		i++;
	paths = ft_split(envp[i] + 5, ':');
	i = -1;
	while (paths[++i])
	{
		part_path = ft_strjoin(paths[i], "/");
		path = ft_strjoin(part_path, cmd);
		free(part_path);
		if (access(path, F_OK) == 0)
			return (path);
		free(path);
	}
	i = -1;
	while (paths[++i])
		free(paths[i]);
	return (free(paths), NULL);
}

void	execute(char *av, char **envp)
{
	char	*path;
	char	**cmd;
	int		i;

	i = -1;
	cmd = ft_split(av, ' ');
	path = find_path(cmd[0], envp);
	if (!path)
	{
		while (cmd[++i])
			free(cmd[i]);
		free(cmd);
		error_handling("command not found");
	}
	if (execve(path, cmd, envp) == -1)
	{
		free(path);
		free(cmd);
		error_handling("execve");
	}
}

void	child_process(char *av, char **envp, int *fd, t_pipex tab)
{
	if (dup2(tab.in_fd, STDIN_FILENO) == -1)
		error_handling("dup2 infile");
	close(tab.in_fd);
	if (dup2(fd[1], STDOUT_FILENO) == -1)
		error_handling("dup2 pipe write end");
	close(fd[0]);
	execute(av, envp);
}

void	parent_process(char *av, char **envp, int *fd, t_pipex tab)
{
	if (dup2(fd[0], STDIN_FILENO) == -1)
		error_handling("dup2 pipe read end");
	if (dup2(tab.out_fd, STDOUT_FILENO) == -1)
		error_handling("dup2 outfile");
	close(tab.in_fd);
	close(fd[1]);
	execute(av, envp);
}
