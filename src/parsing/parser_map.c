/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-vda <jose-vda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23                                #+#    #+#             */
/*   Updated: 2026/02/23                                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cube.h"

int	is_map_line(char *line)
{
	int	i;

	if (!line || !line[0])
		return (0);
	i = 0;
	while (line[i])
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != '2' && line[i] != '3'
			&& line[i] != 'D' && line[i] != 'N' && line[i] != 'S' && line[i] != 'E'
			&& line[i] != 'W' && line[i] != 'K' && line[i] != 'X' && line[i] != 'P'
			&& line[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}

static void	set_player_spawn(t_game *game, int i, int j, char c)
{
	game->player.x = j + 0.5;
	game->player.y = i + 0.5;
	if (c == 'N')
	{
		game->player.dir_x = 0;
		game->player.dir_y = -1;
		game->player.plane_x = 0.66;
		game->player.plane_y = 0;
	}
	else if (c == 'S')
	{
		game->player.dir_x = 0;
		game->player.dir_y = 1;
		game->player.plane_x = -0.66;
		game->player.plane_y = 0;
	}
	else if (c == 'E')
	{
		game->player.dir_x = 1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = 0.66;
	}
	else if (c == 'W')
	{
		game->player.dir_x = -1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = -0.66;
	}
	game->map[i][j] = '0';
}

int	find_and_set_spawn(t_game *game)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width && game->map[i][j])
		{
			if (game->map[i][j] == 'N' || game->map[i][j] == 'S'
				|| game->map[i][j] == 'E' || game->map[i][j] == 'W')
			{
				if (count++)
				{
					printf("Error\nDuplicate player spawn\n");
					return (0);
				}
				set_player_spawn(game, i, j, game->map[i][j]);
			}
			j++;
		}
		i++;
	}
	if (count == 0)
	{
		printf("Error\nNo player spawn (N/S/E/W) in map\n");
		return (0);
	}
	return (1);
}

static int	cell_is_outside(t_game *game, int y, int x)
{
	if (y < 0 || y >= game->map_height)
		return (1);
	if (x < 0 || x >= game->map_width)
		return (1);
	if (x >= ft_strlen(game->map[y]))
		return (1);
	return (game->map[y][x] == ' ');
}

int	validate_map_closed(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width && game->map[i][j])
		{
			if (game->map[i][j] == '0' || game->map[i][j] == 'N'
				|| game->map[i][j] == 'S' || game->map[i][j] == 'E'
				|| game->map[i][j] == 'W' || game->map[i][j] == 'K'
				|| game->map[i][j] == 'X' || game->map[i][j] == 'P')
			{
				if (cell_is_outside(game, i - 1, j))
				{
					printf("Error\nMap not closed (hole near %d,%d)\n", j, i);
					return (0);
				}
				if (cell_is_outside(game, i + 1, j))
				{
					printf("Error\nMap not closed (hole near %d,%d)\n", j, i);
					return (0);
				}
				if (cell_is_outside(game, i, j - 1))
				{
					printf("Error\nMap not closed (hole near %d,%d)\n", j, i);
					return (0);
				}
				if (cell_is_outside(game, i, j + 1))
				{
					printf("Error\nMap not closed (hole near %d,%d)\n", j, i);
					return (0);
				}
			}
			j++;
		}
		i++;
	}
	return (1);
}
