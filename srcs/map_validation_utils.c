/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@42sp.org.br>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 20:09:52 by jose-cad          #+#    #+#             */
/*   Updated: 2025/10/13 20:12:08 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	check_retangularity(t_game *game)
{
	int	i;

	i = 0;
	while (game->map[i])
	{
		if (ft_strlen(game->map[i]) != (size_t)game->map_width)
		{
			free_map(game->map);
			error_exit("Map is not rectangular.");
		}
		i++;
	}
}

void	check_walls(t_game *game)
{
	int	i;

	i = 0;
	while (game->map[0][i] && game->map[game->map_height - 1][i])
	{
		if (game->map[0][i] != '1' || game->map[game->map_height - 1][i] != '1')
		{
			free_map(game->map);
			error_exit("Map is not enclosed by walls (top/bottom).");
		}
		i++;
	}
	i = 1;
	while (i < game->map_height - 1)
	{
		if (game->map[i][0] != '1' ||
			game->map[i][game->map_width - 1] != '1')
		{
			free_map(game->map);
			error_exit("Map is not enclosed by walls (sides).");
		}
		i++;
	}
}

void	count_and_locate(t_game *game, int i, int j, int *counts)
{
	if (game->map[i][j] == 'P')
	{
		counts[0]++;
		game->player_x = j;
		game->player_y = i;
	}
	else if (game->map[i][j] == 'E')
		counts[1]++;
	else if (game->map[i][j] == 'C')
		game->collectibles++;
	else if (game->map[i][j] != '0' && game->map[i][j] != '1')
	{
		free_map(game->map);
		error_exit("Map contains invalid character.");
	}
}
