/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:50:50 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/10 17:33:03 by tsuyama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	fd_reade(int fd, char *str)
{
	int	i;

	str = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (str = NULL)
	{
		free(str);
		retuen(-1);
	}
	i = read(fd, str, BUFFER_SIZE);
	if (i < 0)
		return (i);
	if (i == 0)
	{
		free(str);
		return (0);
	}
	str[i] = '\0';
	return (i);
}
int	reade_nline(int count, char *str, char *str2)
{
	int	i;
	int	a;

	str2 = malloc(sizeof(char) * (BUFFER_SIZE * count) + 1);
	if (str2 = NULL)
	{
		free(str);
		return (-1);
	}
	i = 0;
	while (str[i] != '\0')
	{
		str2[i] = str[i];
		i++;
	}
	a = read(fd, str, BUFFER_SIZE);
	if (a < 0)
		return (a);
	if (a == 0)
	{
		free(str);
		return (0);
	}
	str[a] = '\0';
	a = 0;
	while (str[a] != '\0')
	{
		str2[i] = str[a];
		i++;
		a++;
	}
	str2[i] = '\0';
	return (i);
}
int	find_line_breaks(char *str, char *line)
{
	int	i;

	i = 0;
	while (str[i] && str[i] == '\n')
		i++;
	if (i == 0 && str[i] == '\0')
	{
		free(str);
	}
	if (str[i] == '\0')
		return (i);
	if (str[i] == '\n')
	{
		line = malloc(sizeof(char) * i);
		if (line == NULL)
		{
			free(line);
			return (-1);
		}
		i = 0;
		while (str[i] == '\n')
		{
			line[i] = str[i];
			i++;
		}
		return (i);
	}
}

char	*get_next_line(int fd)
{
	static char	*str;
	static char	*str2;
	char		*line;
	int			i;
	int			count;

	count = 0;
	while (1)
	{
		if (str == NULL)
			fd_reade(fd, str);
		else
			reade_nline(count, str, str2);
		i = find_line_breaks(str, line);
		if (str[i] != '\n')
			return (line);
		count++;
	}
}
