/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_resources.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-vda <jose-vda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23                                #+#    #+#             */
/*   Updated: 2026/02/23                                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cube.h"

void	free_map(t_game *game)
{
	int	i;

	if (game->map_name)
	{
		free(game->map_name);
		game->map_name = NULL;
	}
	if (!game->map)
		return ;
	i = 0;
	while (i < game->map_height)
	{
		free(game->map[i]);
		i++;
	}
	free(game->map);
	game->map = NULL;
}

void	free_textures(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < 6)
	{
		if (game->tex_path[i])
		{
			free(game->tex_path[i]);
			game->tex_path[i] = NULL;
		}
		j = 0;
		while (j < i && game->tex[j].img != game->tex[i].img)
			j++;
		if (j >= i && game->tex[i].img && game->mlx)
		{
			mlx_destroy_image(game->mlx, game->tex[i].img);
			game->tex[i].img = NULL;
		}
		else
			game->tex[i].img = NULL;
		i++;
	}
	if (game->has_ceiling_tex && game->ceiling_tex.img && game->mlx)
	{
		mlx_destroy_image(game->mlx, game->ceiling_tex.img);
		game->ceiling_tex.img = NULL;
	}
	else
		game->ceiling_tex.img = NULL;
	if (game->img.img && game->mlx)
	{
		mlx_destroy_image(game->mlx, game->img.img);
		game->img.img = NULL;
	}
	if (game->floor_tex.img && game->mlx)
	{
		mlx_destroy_image(game->mlx, game->floor_tex.img);
		game->floor_tex.img = NULL;
	}
	if (game->floor_tex_sunny.img && game->mlx)
	{
		mlx_destroy_image(game->mlx, game->floor_tex_sunny.img);
		game->floor_tex_sunny.img = NULL;
	}
	if (game->ceiling_tex_path)
	{
		free(game->ceiling_tex_path);
		game->ceiling_tex_path = NULL;
	}
}

void	free_mlx(t_game *game)
{
	if (game->win && game->mlx)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx)
	{
# ifndef __APPLE__
		mlx_destroy_display(game->mlx);
# endif
		free(game->mlx);
		game->mlx = NULL;
	}
}
