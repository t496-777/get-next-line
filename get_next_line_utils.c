/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 21:20:32 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/17 20:25:59 by tsuyama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	read_fd(int fd, t_str_info *str_info)
{
	int	i;

	str_info->str = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (str_info->str == NULL)
	{
		str_info->r_check = -1;
		return (str_info->r_check);
	}
	i = read(fd, str_info->str, BUFFER_SIZE);
	if (i >= 0)
		str_info->str[i] = '\0';
	if (i < 0)
	{
		free(str_info->str);
		str_info->str = NULL;
	}
	str_info->r_check = i;
	return (i);
}

int	find_line_breaks(t_str_info *str_info)
{
	ssize_t	i;
	char	*str;

	str = str_info->str;
	i = 0;
	while (str[i] != '\n' && str[i] != '\0')
		i++;
	if (str[i] == '\n')
	{
		i++;
		str_info->len = i;
		return (0);
	}
	else if (str[i] == '\0')
		str_info->len = i;
	return (1);
}

static char	*remaining(t_str_info *str_info)
{
	ssize_t	i;
	char	*new_str;

	i = 0;
	while (str_info->str[str_info->len + i] != '\0')
		i++;
	new_str = malloc(sizeof(char) * i + 1);
	if (new_str == NULL)
	{
		free(str_info->str);
		str_info->str = NULL;
		return (NULL);
	}
	i = 0;
	while (str_info->str[str_info->len + i] != '\0')
	{
		new_str[i] = str_info->str[str_info->len + i];
		i++;
	}
	new_str[i] = '\0';
	free(str_info->str);
	str_info->str = new_str;
	str_info->len = i;
	return (new_str);
}

char	*make_line(t_str_info *str_info)
{
	char	*line;
	ssize_t	i;

	i = str_info->len;
	line = malloc(sizeof(char) * i + 1);
	if (line == NULL)
	{
		free(str_info->str);
		str_info->str = NULL;
		return (NULL);
	}
	i = -1;
	while (++i < str_info->len)
		line[i] = str_info->str[i];
	line[i] = '\0';
	if (remaining(str_info) == NULL)
	{
		free(line);
		return (NULL);
	}
	if (str_info->r_check == 0)
		free(str_info->str);
	if (str_info->r_check == 0)
		str_info->str = NULL;
	return (line);
}

char	*str_join(t_str_info *str_info, int fd)
{
	ssize_t	i;
	char	*new_str;

	new_str = malloc(sizeof(char) * BUFFER_SIZE + str_info->len + 1);
	if (new_str == NULL)
	{
		free(str_info->str);
		str_info->str = NULL;
		return (NULL);
	}
	i = -1;
	while (str_info->str[++i] != '\0')
		new_str[i] = str_info->str[i];
	free(str_info->str);
	str_info->str = NULL;
	str_info->r_check = read(fd, new_str + i, BUFFER_SIZE);
	if (str_info->r_check < 0)
	{
		free(new_str);
		return (NULL);
	}
	str_info->len = i + str_info->r_check;
	new_str[str_info->len] = '\0';
	str_info->str = new_str;
	return (str_info->str);
}
