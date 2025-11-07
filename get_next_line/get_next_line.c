/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 21:25:55 by haallaou          #+#    #+#             */
/*   Updated: 2024/12/31 17:39:03 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_strfredom(char **str);
char	*ft_reading(int fd, char *reserve);
char	*ft_checking(char *reserve);
char	*ft_leftover(char *reserve);

char	*get_next_line(int fd)
{
	static char	*contener;
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	contener = ft_reading(fd, contener);
	if (!contener)
		return (NULL);
	line = ft_checking(contener);
	contener = ft_leftover(contener);
	return (line);
}

void	ft_strfredom(char **str)
{
	if (*str)
	{
		free(*str);
		*str = NULL;
	}
}

char	*ft_reading(int fd, char *reserve)
{
	char	*buffer;
	char	*temp;
	ssize_t	bytes;

	buffer = malloc(((size_t)BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (!ft_strchr(reserve, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
		{
			ft_strfredom(&reserve);
			ft_strfredom(&buffer);
			return (NULL);
		}
		buffer[bytes] = '\0';
		temp = reserve;
		reserve = ft_strjoin(reserve, buffer);
		ft_strfredom(&temp);
	}
	ft_strfredom(&buffer);
	return (reserve);
}

char	*ft_checking(char *reserve)
{
	char	*line;
	size_t	i;

	i = 0;
	if (!reserve || *reserve == '\0')
		return (NULL);
	while (reserve[i] && reserve[i] != '\n')
		i++;
	line = (char *)malloc(sizeof(char) * (i + 2));
	if (!line)
		return (NULL);
	ft_strlcpy(line, reserve, i + 1);
	if (reserve[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*ft_leftover(char *reserve)
{
	char	*leftover;
	size_t	i;
	size_t	k;

	i = 0;
	while (reserve[i] && reserve[i] != '\n')
		i++;
	if (!reserve[i])
	{
		ft_strfredom(&reserve);
		return (NULL);
	}
	k = ft_strlen(reserve) - i;
	leftover = (char *)malloc(sizeof(char) * (k + 1));
	if (!leftover)
		return (NULL);
	i++;
	ft_strlcpy(leftover, reserve + i, k);
	ft_strfredom(&reserve);
	return (leftover);
}
// int	main(void)
// {
// 	int		fd1;
// 	// int		fd2;
// 	char	*line;
// 	fd1 = open("file1.txt", O_RDONLY);
// 	// fd2 = open("file2.txt", O_RDONLY);
// 	 while((line = get_next_line(fd1)))
// 	 {
// 		printf("file 1 -> %s", line);
// 		free(line)
// 	 }
	// 
	// 
// (line = get_next_line(fd2));
// 		printf("file 2 -> %s", line);
// 		free(line);
	// close(fd1);
// 	close(fd2);
// }
// int main()
// {
// 	int fd;
// 	char *line;
// 	fd = open("get_next_line.h", 00);
// 	line = get_next_line(fd);
// 	printf("%s", line);
// 	free(line);
// }	