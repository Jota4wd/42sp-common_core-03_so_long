/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_flood_fill_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@42sp.org.br>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 10:06:58 by jose-cad          #+#    #+#             */
/*   Updated: 2026/11/15 18:30:00 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	run_bfs(t_game *game, char **cp);
static void	expand_node(t_game *game, char **cp, int *q, int *st);
static void	visit_tile(t_game *game, char **cp, int *q, int *st);
static int	check_reachable_tiles(t_game *game, char **map_copy);

void	check_path(t_game *game)
{
	char	**map_copy;

	map_copy = copy_map(game->map, game->map_height);
	if (!map_copy)
	{
		free_map(game->map);
		error_exit("Failed to allocate memory for map copy.");
	}
	run_bfs(game, map_copy);
	if (check_reachable_tiles(game, map_copy) == 0)
	{
		free_map(map_copy);
		free_map(game->map);
		error_exit("Unreachable exit.");
	}
	free_map(map_copy);
}

static void	run_bfs(t_game *game, char **cp)
{
	int	*queue;
	int	head;
	int	st[4];

	queue = malloc(sizeof(int) * (size_t)game->map_width * game->map_height);
	if (!queue)
	{
		free_map(cp);
		free_map(game->map);
		error_exit("Failed to allocate flood fill queue.");
	}
	cp[game->player_y][game->player_x] = 'F';
	queue[0] = game->player_y * game->map_width + game->player_x;
	head = 0;
	st[1] = 1;
	while (head < st[1])
	{
		st[0] = queue[head++];
		expand_node(game, cp, queue, st);
	}
	free(queue);
}

static void	expand_node(t_game *game, char **cp, int *q, int *st)
{
	int	y;
	int	x;

	y = st[0] / game->map_width;
	x = st[0] % game->map_width;
	st[2] = y + 1;
	st[3] = x;
	visit_tile(game, cp, q, st);
	st[2] = y - 1;
	visit_tile(game, cp, q, st);
	st[2] = y;
	st[3] = x + 1;
	visit_tile(game, cp, q, st);
	st[3] = x - 1;
	visit_tile(game, cp, q, st);
}

static void	visit_tile(t_game *game, char **cp, int *q, int *st)
{
	int	y;
	int	x;

	y = st[2];
	x = st[3];
	if (y < 0 || y >= game->map_height || x < 0 || x >= game->map_width)
		return ;
	if (cp[y][x] == '1' || cp[y][x] == 'F' || cp[y][x] == ENEMY_CHAR)
		return ;
	if (cp[y][x] == 'E')
	{
		cp[y][x] = 'F';
		return ;
	}
	cp[y][x] = 'F';
	q[st[1]++] = y * game->map_width + x;
}

static int	check_reachable_tiles(t_game *game, char **map_copy)
{
	int	y;
	int	x;
	int	e_reached;

	y = 0;
	e_reached = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			if (map_copy[y][x] == 'C')
			{
				free_map(map_copy);
				free_map(game->map);
				error_exit("Unreachable collectible(s).");
			}
			if (game->map[y][x] == 'E' && map_copy[y][x] == 'F')
				e_reached = 1;
			x++;
		}
		y++;
	}
	return (e_reached);
}
