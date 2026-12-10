/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsuyama <tsuyama@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:50:50 by tsuyama           #+#    #+#             */
/*   Updated: 2026/12/10 21:57:20 by tsuyama          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

typedef struct s_str_info
{
	char	*str;
	int		i;
}			t_str_info;
int	rede_fd(int fd, t_str_info *str_info)
{
	int	i;

	str_info->str = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (str_info->str == NULL)
	{
		free(str_info->str);
		return (-1);
	}
	i = read(fd, str_info->str, BUFFER_SIZE);
	return (i);
}
int	find_line_breaks(char *str, int i)
{
	int	a;

	i = 0;
	while (str[i + a] != '\n' && str[i + a] != '\0')
		a++;
	if (str[i + a] == '\n')
		return (i + a);
	else if (str[i] == '\0')
		return (0);
}
char	*make_line(t_str_info *str_info, int i)
{
	char	*line;
	int		a;

	line = malloc(sizeof(char) * i + 1);
	if (line == NULL)
	{
		free(line);
		return (NULL);
	}
	a = 0;
	while (a < i)
	{
		line[a] = str_info->str[str_info->i + a];
		a++;
	}
	line[a] = '\0';
	str_info->i += a;
	return (line);
}
int	str_join(char *str, int count, int fd)
{
	int		i;
	int		a;
	char	*new_str;

	new_str = malloc(sizeof(char) * BUFFER_SIZE * count + 1);
	if (new_str == NULL)
	{
		free(new_str);
		return (-1);
	}
	i = 0;
	while (str[i + str_join->i] == '\0')
	{
		new_str[i] = str[i + str_join->i];
		i++;
	}
	free(str);
	read(fd, str);
	while (str[a] == '\0')
	{
		new_str[i] = str[a];
		i++;
		a++;
	}
	free(str);
	str[a] = '\0';
	str_join->i = 0;
	return (0);
}
char	*get_next_line(int fd)
{
	static t_str_info	str_info;
	char				*line;
	int					r_check;
	int					line_check;
	int					count;

	count = 2;
	while (1)
	{
		if (str == NULL)
			r_check = read_fd(fd, str_info);
		if (r_check < 0)
			return (NULL);
		line_check = find_line_breaks(str_info.str);
		if (line_check != 0)
			return (make_line(str_info.str, line_check));
		if(str_join
	}
}
