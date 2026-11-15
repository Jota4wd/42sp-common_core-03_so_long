/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_bonus.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@42sp.org.br>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 10:46:53 by jose-cad          #+#    #+#             */
/*   Updated: 2025/10/13 19:32:54 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "so_long_bonus.h"

void	render_tile(t_game *game, int x, int y)
{
	void	*sprite;

	sprite = NULL;
	if (game->map[y][x] == '1')
		sprite = game->sprites[SPRITE_WALL].img;
	else if (game->map[y][x] == 'C')
		sprite = game->sprites[SPRITE_COLLECTIBLE].img;
	else if (game->map[y][x] == 'E')
		sprite = game->sprites[SPRITE_EXIT].img;
	else
		sprite = game->sprites[SPRITE_EMPTY].img;
	if (sprite)
		mlx_put_image_to_window(game->mlx, game->win, sprite,
			x * TILE_SIZE, y * TILE_SIZE);
}

int	render_game(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			render_tile(game, x, y);
			x++;
		}
		y++;
	}
	render_enemies(game);
	mlx_put_image_to_window(game->mlx, game->win,
		game->player_frames[game->current_frame].img,
		game->player_x * TILE_SIZE, game->player_y * TILE_SIZE);
	render_ui(game);
	return (0);
}

int	game_loop(t_game *game)
{
	struct timeval	tv;
	long			now_ms;

	if (game->game_over)
		return (0);
	gettimeofday(&tv, NULL);
	now_ms = tv.tv_sec * 1000L + tv.tv_usec / 1000L;
	if (now_ms - game->last_tick_ms < FRAME_MS)
		return (0);
	game->last_tick_ms = now_ms;
	update_animation(game);
	update_enemies(game);
	if (check_enemy_collision(game))
	{
		ft_printf("\n💀 GAME OVER! You were caught by an enemy!\n");
		ft_printf("Moves: %d\n", game->moves);
		game->game_over = 1;
		close_game(game);
	}
	render_game(game);
	return (0);
}

static void	draw_counter(t_game *game, char *label, int value, int y)
{
	char	*num;
	char	*text;

	num = ft_itoa(value);
	if (!num)
		return ;
	text = ft_strjoin(label, num);
	free(num);
	if (!text)
		return ;
	mlx_string_put(game->mlx, game->win, 10, y, 0xFFFFFF, text);
	free(text);
}

void	render_ui(t_game *game)
{
	draw_counter(game, "Moves: ", game->moves, 20);
	draw_counter(game, "Collected: ", game->collected, 40);
}
