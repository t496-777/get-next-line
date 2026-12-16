/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:50:50 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/16 22:31:24 by tsuyama          ###   ########.fr       */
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
		}
		if (find_line_breaks(&str_info) == 0 || (str_info.r_check == 0
				&& str_info.len != 0))
			return (make_line(&str_info));
		if (str_info.r_check == 0 && str_info.len == 0)
		{
			free(str_info.str);
			str_info.str = NULL;
			return (NULL);
		}
		if (str_join(&str_info, fd) == NULL)
			return (NULL);
	}
}
