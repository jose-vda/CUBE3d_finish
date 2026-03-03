/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-vda <jose-vda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23                                #+#    #+#             */
/*   Updated: 2026/02/23                                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cube.h"

static void	draw_minimap_cell(t_game *game, int start_row, int start_col,
		int i, int j)
{
	int		sx;
	int		sy;
	char	c;

	sx = MINIMAP_OFFSET_X + j * MINIMAP_TILE;
	sy = MINIMAP_OFFSET_Y + i * MINIMAP_TILE;
	if (start_col + j >= ft_strlen(game->map[start_row + i]))
		return ;
	c = game->map[start_row + i][start_col + j];
	if (c == '1' || c == '2' || c == '3' || c == ' ')
		draw_rect(&game->img, sx, sy, MINIMAP_TILE, MINIMAP_TILE, MINIMAP_WALL);
	else if (c == 'D')
		draw_rect(&game->img, sx, sy, MINIMAP_TILE, MINIMAP_TILE,
			door_is_open(game, start_row + i, start_col + j)
			? MINIMAP_FLOOR : MINIMAP_DOOR);
	else if (c == 'K')
		draw_rect(&game->img, sx, sy, MINIMAP_TILE, MINIMAP_TILE, MINIMAP_KEY);
	else if (c == 'X')
		draw_rect(&game->img, sx, sy, MINIMAP_TILE, MINIMAP_TILE, MINIMAP_EXIT);
	else if (c == 'P')
		draw_rect(&game->img, sx, sy, MINIMAP_TILE, MINIMAP_TILE,
			cell_is_pushed(game, start_row + i, start_col + j)
			? MINIMAP_FLOOR : MINIMAP_PUSH);
	else
		draw_rect(&game->img, sx, sy, MINIMAP_TILE, MINIMAP_TILE, MINIMAP_FLOOR);
}

void	draw_minimap_grid(t_game *game, int start_row, int start_col)
{
	int	i;
	int	j;

	i = 0;
	while (i < MINIMAP_MAX_H && start_row + i < game->map_height)
	{
		j = 0;
		while (j < MINIMAP_MAX_W && start_col + j < game->map_width)
		{
			draw_minimap_cell(game, start_row, start_col, i, j);
			j++;
		}
		i++;
	}
}
