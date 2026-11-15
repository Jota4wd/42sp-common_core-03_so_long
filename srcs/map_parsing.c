/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@42sp.org.br>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 20:13:00 by jose-cad          #+#    #+#             */
/*   Updated: 2026/11/15 18:28:00 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	*grow_buf(char *buf, size_t len, size_t *cap);
static char	*read_fd_all(int fd);
static void	check_map_lines(const char *str);

void	read_map(t_game *game, char *filename)
{
	int		fd;
	char	*map_str;
	int		i;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit("Could not open map file.");
	map_str = read_fd_all(fd);
	close(fd);
	if (!map_str)
		error_exit("Failed to read map file.");
	check_map_lines(map_str);
	game->map = ft_split(map_str, '\n');
	free(map_str);
	if (!game->map || !game->map[0])
	{
		free_map(game->map);
		error_exit("Failed to split map.");
	}
	i = 0;
	while (game->map[i])
		i++;
	game->map_height = i;
	game->map_width = ft_strlen(game->map[0]);
}

static char	*grow_buf(char *buf, size_t len, size_t *cap)
{
	char	*next;

	if (*cap - len - 1 >= 1024)
		return (buf);
	*cap *= 2;
	next = malloc(*cap);
	if (!next)
	{
		free(buf);
		return (NULL);
	}
	ft_memcpy(next, buf, len);
	free(buf);
	return (next);
}

static char	*read_fd_all(int fd)
{
	char	*buf;
	size_t	len;
	size_t	cap;
	ssize_t	bytes;

	cap = 4096;
	len = 0;
	buf = malloc(cap);
	bytes = 1;
	while (buf && bytes > 0)
	{
		buf = grow_buf(buf, len, &cap);
		if (buf)
			bytes = read(fd, buf + len, cap - len - 1);
		if (buf && bytes > 0)
			len += (size_t)bytes;
	}
	if (!buf || bytes < 0)
	{
		free(buf);
		return (NULL);
	}
	buf[len] = '\0';
	return (buf);
}

static void	check_map_lines(const char *str)
{
	size_t	i;

	if (!str || !str[0])
	{
		free((void *)str);
		error_exit("Map file is empty.");
	}
	if (str[0] == '\n')
	{
		free((void *)str);
		error_exit("Map contains leading empty line.");
	}
	i = 0;
	while (str[i])
	{
		if (str[i] == '\n' && str[i + 1] == '\n')
		{
			free((void *)str);
			error_exit("Map contains empty line.");
		}
		i++;
	}
}

void	error_exit(char *message)
{
	if (message)
	{
		write(2, "Error\n", 6);
		write(2, message, ft_strlen(message));
		write(2, "\n", 1);
	}
	exit(EXIT_FAILURE);
}
