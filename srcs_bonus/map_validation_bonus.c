/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@42sp.org.br>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 10:08:16 by jose-cad          #+#    #+#             */
/*   Updated: 2025/10/08 10:08:18 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	validate_map(t_game *game)
{
	check_retangularity(game);
	if (game->map_height < 3 || game->map_width < 3)
	{
		free_map(game->map);
		error_exit("Map is too small.");
	}
	check_walls(game);
	check_components(game);
	check_path(game);
}

void	check_components(t_game *game)
{
	int	i;
	int	j;
	int	counts[2];

	game->collectibles = 0;
	counts[0] = 0;
	counts[1] = 0;
	i = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			count_and_locate(game, i, j, counts);
			j++;
		}
		i++;
	}
	if (counts[0] != 1 || counts[1] != 1 || game->collectibles < 1)
	{
		free_map(game->map);
		error_exit("Map must contain exactly 1 'P', 1 'E', "
			"and at least 1 'C'.");
	}
}
