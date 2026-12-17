/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 19:27:12 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/17 18:18:18 by tsuyama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4096
# endif

# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_str_info
{
	char	*str;
	int		i;
	ssize_t	r_check;
	ssize_t	len;
}			t_str_info;

int			read_fd(int fd, t_str_info *str_info);
int			find_line_breaks(t_str_info *str_info);
char		*make_line(t_str_info *str_info);
char		*str_join(t_str_info *str_info, int fd);
char		*get_next_line(int fd);

#endif
