/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:50:50 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/15 19:26:55 by tsuyama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_str_info
{
	char	*str;
	int		r_check;
	int		len;
}			t_str_info;

int			BUFFER_SIZE = 3;

int	read_fd(int fd, t_str_info *str_info)
{
	int	i;

	str_info->str = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (str_info->str == NULL)
	{
		free(str_info->str);
		return (-1);
	}
	i = read(fd, str_info->str, BUFFER_SIZE);
	if (i >= 0)
		str_info->str[i] = '\0';
	str_info->r_check = i;
	return (i);
}
int	find_line_breaks(t_str_info *str_info)
{
	int		i;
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
char	*remaining(t_str_info *str_info)
{
	int		i;
	char	*new_str;

	i = 0;
	while (str_info->str[str_info->len + i] != '\0')
		i++;
	new_str = malloc(sizeof(char) * i + 1);
	if (new_str == NULL)
	{
		free(new_str);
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
	int		i;

	i = str_info->len;
	line = malloc(sizeof(char) * i + 1);
	if (line == NULL)
	{
		free(line);
		return (NULL);
	}
	i = 0;
	while (i < str_info->len)
	{
		line[i] = str_info->str[i];
		i++;
	}
	line[i] = '\0';
	if (remaining(str_info) == NULL)
		return (NULL);
	if (str_info->r_check == 0)
	{
		free(str_info->str);
		str_info->str = NULL;
	}
	return (line);
}

char	*str_join(t_str_info *str_info, int fd)
{
	int		i;
	int		a;
	char	*new_str;

	new_str = malloc(sizeof(char) * BUFFER_SIZE + str_info->len + 1);
	if (new_str == NULL)
	{
		free(new_str);
		return (NULL);
	}
	i = 0;
	while (str_info->str[i] != '\0')
	{
		new_str[i] = str_info->str[i];
		i++;
	}
	free(str_info->str);
	if (read_fd(fd, str_info) < 0)
		return (NULL);
	a = 0;
	while (str_info->str[a] != '\0')
	{
		new_str[i + a] = str_info->str[a];
		a++;
	}
	free(str_info->str);
	new_str[i + a] = '\0';
	str_info->str = new_str;
	str_info->len = i + a;
	return (new_str);
}
char	*get_next_line(int fd)
{
	static t_str_info	str_info;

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
		if (str_info.r_check < 0)
			return (NULL);
		if (find_line_breaks(&str_info) == 0)
			return (make_line(&str_info));
		if (str_info.r_check == 0)
			return (make_line(&str_info));
		if (str_join(&str_info, fd) == NULL)
			return (NULL);
	}
}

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
