/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosafa <mosafa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 10:49:26 by mosafa            #+#    #+#             */
/*   Updated: 2025/11/27 15:05:06 by mosafa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdio.h>
#include <fcntl.h>

static int	new_line(char *str, int n, int stop)
{
	int	i;

	if (str == NULL)
		return (-1);
	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	if (i < n && stop == 1)
		return (i);
	return (-1);
}

static char	*get_left(char *str, int n)
{
	int		i;
	char	*s;

	if (str == NULL)
		return (NULL);
	i = 0;
	while (str[i])
		i++;
	if (i == 0)
	{
		free (str);
		return (NULL);
	}
	s = malloc (i - n + 1);
	i = 0;
	while (str[i + n])
	{
		s[i] = str[n + i];
		i++;
	}
	s[i] = '\0';
	free (str);
	return (s);
}

static char	*helper(char *left[], char **result, int fd, int f)
{
	char	*buff;
	int		s;

	buff = malloc(BUFFER_SIZE + 1);
	while (f == -1)
	{
		s = read(fd, buff, BUFFER_SIZE);
		if ((s == 0 && ft_strlen_n(*result) == 0) || s == -1)
		{
			free(*result);
			free(buff);
			return (NULL);
		}
		buff[s] = '\0';
		*result = ft_strjoin_n(*result, buff);
		f = new_line(buff, BUFFER_SIZE, 1);
	}
	if (buff[f] == '\0')
		free(buff);
	else
		left[fd] = get_left(buff, f + 1);
	return (*result);
}

char	*get_next_line(int fd)
{
	static char	*left[1024];
	char		*result;
	int			f;

	f = -1;
	result = ft_empty();
	if (left[fd] == NULL)
		left[fd] = ft_empty();
	result = ft_strjoin_n(result, left[fd]);
	if (new_line(left[fd], BUFFER_SIZE, 0) != -1)
	{
		left[fd] = get_left(left[fd], new_line(left[fd], BUFFER_SIZE, 0) + 1);
		return (result);
	}
	free (left[fd]);
	left[fd] = NULL;
	return (helper(left, &result, fd, f));
}

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("test.txt", O_RDONLY);
// 	while (1)
// 	{
// 		line = get_next_line(fd);
// 		if (line == NULL)
// 			break ;
// 		printf("-%s", line);
// 		free(line);
// 	}
// 	printf("-%s", line);
// 	return (0);
// }
