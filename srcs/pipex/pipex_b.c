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
#include <sys/wait.h>

int	main(int ac, char **av, char **envp)
{
	int			i;
	t_pipex		tab;

	if (ac >= 5)
	{
		i = 2;
		tab = ft_init_pipex(ac, av);
		dup2(tab.in_fd, STDIN_FILENO);
		i = 2;
		while (i < ac - 2)
			child(av[i++], envp);
		dup2(tab.out_fd, STDOUT_FILENO);
		execute(av[ac - 2], envp);
		ft_free_args(tab);
	}
	else
		error_args();
}
