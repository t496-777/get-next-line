/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:50:50 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/07 22:02:12 by tsuyama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	fd_reade(int fd, char *str)
{
	str = malloc(sizeof(char) * BUFFER_SIZE + 1);
	reade(fd, str, BUFFER_SIZE);
	return (0);
}
int	find_line_breaks(char *str, char *line)
{
	char	*line;
	int		i;

	i = 0;
	while (str[i] && str[i] == '\n')
		i++;
	if (str[i] == '\0')
		return (-1);
	if (str[i] == '\n')
	{
		line = malloc(sizeof(char) * i);
		if (line == NULL)
		{
			free(line);
			return (0);
		}
		i = 0;
		while (str[i] == '\n')
		{
			line[i] = str[i];
			i++;
		}
		free(str);
		return (0);
	}
}
char	*get_next_line(int fd)
{
	char	*str;
	char	*line;
	int		i;

	while (line)
	{
		fd_reade(fd, str);
		i = find_line_breaks(str, line);
		if (line != NULL && i != -1)
			return (line);
	}
}
