/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enesaydi <infoenesaydn@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 12:37:39 by enesaydi          #+#    #+#             */
/*   Updated: 2025/07/30 20:42:28 by enesaydi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h> 

char	*ft_start_of_text(char *str)
{
	size_t	i;

	if (str == NULL)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	return (ft_substr(str, 0, i));
}

char	*ft_end_of_text(char *str)
{
	size_t	i;
	size_t	j;
	size_t	result;

	if (str == NULL)
		return (NULL);
	i = 0;
	while (str[i])
		i++;
	j = 0;
	while (str[j] && str[j] != '\n')
		j++;
	if (str[j] == '\n')
		j++;
	result = i - j;
	return (ft_substr(str, j, result));
}

static char	*error(ssize_t bytes_read, char *str)
{
	if (bytes_read < 0)
	{
		free(str);
		return (NULL);
	}
	if (!str)
		return (ft_strdup(""));
	return (str);
}

char	*ft_read_to_save(int fd, char *str)
{
	char	*buffer;
	char	*temp;
	ssize_t	bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0 && (!str || !ft_strchr(str, '\n')))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		str = error(bytes_read, str);
		if (!str || bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = str;
		str = ft_strjoin(temp, buffer);
		free(temp);
	}
	free(buffer);
	return (str);
}

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*line;
	char		*temp;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	saved = ft_read_to_save(fd, saved);
	if (!saved || saved[0] == '\0')
	{
		free(saved);
		saved = NULL;
		return (NULL);
	}
	line = ft_start_of_text(saved);
	temp = saved;
	saved = ft_end_of_text(saved);
	free(temp);
	return (line);
}
