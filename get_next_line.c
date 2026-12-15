/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:50:50 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/15 21:21:16 by tsuyama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_str_info	str_info;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	while (1)
	{
		if (str_info.str == NULL)
		{
			read_fd(fd, &str_info);
			if (str_info.r_check < 0)
				return (NULL);
			if (str_info.r_check == 0)
			{
				free(str_info.str);
				return (NULL);
			}
		}
		if (find_line_breaks(&str_info) == 0)
			return (make_line(&str_info));
		if (str_info.r_check == 0)
			return (make_line(&str_info));
		if (str_join(&str_info, fd) == NULL)
			return (NULL);
	}
}

#include <stdio.h>

int	main(void)
{
	char	*str;
	int		fd;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
		return (0);
	while (1)
	{
		str = get_next_line(fd);
		if (str == NULL)
		{
			close(fd);
			return (0);
		}
		printf("%s", str);
		free(str);
	}
}
