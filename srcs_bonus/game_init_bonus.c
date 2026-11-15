/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@42sp.org.br>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 10:02:36 by jose-cad          #+#    #+#             */
/*   Updated: 2025/10/08 12:59:57 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "so_long_bonus.h"

static void	init_mlx(t_game *game);
static void	setup_game_state(t_game *game);
static void	setup_hooks(t_game *game);

void	init_game(t_game *game)
{
	init_mlx(game);
	load_sprites(game);
	load_player_animations(game);
	init_enemies(game);
	setup_game_state(game);
	render_game(game);
	setup_hooks(game);
	mlx_loop(game->mlx);
}

static void	init_mlx(t_game *game)
{
	int	win_width;
	int	win_height;

	game->mlx = mlx_init();
	if (!game->mlx)
	{
		free_map(game->map);
		error_exit("MLX initialization failed");
	}
	win_width = game->map_width * TILE_SIZE;
	win_height = game->map_height * TILE_SIZE;
	game->win = mlx_new_window(game->mlx, win_width, win_height,
			"So Long - Bonus");
	if (!game->win)
	{
		free_game(game);
		error_exit("Window creation failed");
	}
}

static void	setup_game_state(t_game *game)
{
	struct timeval	tv;

	game->moves = 0;
	game->collected = 0;
	game->current_frame = 0;
	game->frame_counter = 0;
	game->enemy_counter = 0;
	game->game_over = 0;
	gettimeofday(&tv, NULL);
	game->last_tick_ms = tv.tv_sec * 1000L + tv.tv_usec / 1000L;
}

static void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 17, 0, (int (*)(void))(void *)close_window, game);
	mlx_hook(game->win, 12, 1L << 15, (int (*)(void))(void *)render_game,
		game);
	mlx_key_hook(game->win, (int (*)(void))(void *)handle_keypress, game);
	mlx_loop_hook(game->mlx, (int (*)(void))(void *)game_loop, game);
}
