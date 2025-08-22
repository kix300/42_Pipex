/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/17 15:20:59 by kduroux           #+#    #+#             */
/*   Updated: 2024/08/30 19:52:16 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "../includes/libft.h"
# include <stdio.h>
# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/wait.h>

# define MAX_FD 100000

typedef struct s_pipex
{
	int		in_fd;
	int		out_fd;
	char	*infile_name;
	char	*outfile_name;
	int		is_invalid_infile;
	char	**cmd_args;
	int		cmd_count;
}	t_pipex;

t_pipex	ft_init_pipex(int ac, char **av);
void	execute(char *av, char **envp);
char	*find_path(char *cmd, char **envp);
void	child_process(char *av, char **envp, int *fd, t_pipex tab);
void	child(char *av, char **envp);
void	parent_process(char *av, char **envp, int *fd, t_pipex tab);

char	*ft_strncpy(char *dest, char *src, unsigned int n);

void	error_args(void);
void	error_handling(char *msg);
void	ft_free_args(t_pipex args);

#endif
