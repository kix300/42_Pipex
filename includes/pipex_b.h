/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_b.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/17 15:20:59 by kduroux           #+#    #+#             */
/*   Updated: 2024/09/17 15:13:25 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_B_H
# define PIPEX_B_H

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
void	child(char *av, char **envp);
int		check(char *av, char **envp);

char	*ft_strncpy(char *dest, char *src, unsigned int n);

void	error_args(void);
void	error_handling(char *msg);
void	ft_free_args(t_pipex args);

#endif
