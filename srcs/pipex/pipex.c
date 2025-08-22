/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/17 15:21:05 by kduroux           #+#    #+#             */
/*   Updated: 2024/08/30 19:51:09 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/pipex.h"

int	main(int ac, char **av, char **envp)
{
	t_pipex		tab;
	pid_t		pid1;
	int			fd[MAX_FD];

	if (ac == 5)
	{
		tab = ft_init_pipex(ac, av);
		if (pipe(fd) == -1)
			error_handling("pipe");
		pid1 = fork();
		if (pid1 == -1)
			error_handling("fork");
		if (pid1 == 0)
			child_process(av[2], envp, fd, tab);
		parent_process(av[3], envp, fd, tab);
		ft_free_args(tab);
	}
	else
		error_args();
}
