/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bigmap.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 17:27:53 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 15:46:19 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub.h"

/* Size in pixels of one map cell so the whole map fits in 80% of screen */
static int	bigmap_tile(t_data *data)
{
	int	tile_w;
	int	tile_h;
	int	tile;

	tile_w = (SCREEN_WIDTH * 80 / 100) / data->map->m_width;
	tile_h = (SCREEN_HEIGHT * 80 / 100) / data->map->m_height;
	tile = tile_w;
	if (tile_h < tile)
		tile = tile_h;
	if (tile < 4)
		tile = 4;
	return (tile);
}

static void	bigmap_frame(t_data *data, t_coords off, t_coords total, int tile)
{
	int	pad;
	int	b;

	pad = tile / 2 + 6;
	b = 6;
	darken_rect(data, (t_coords){0, 0},
		(t_coords){SCREEN_WIDTH, SCREEN_HEIGHT});
	draw_rect(data, (t_coords){off.x - pad - b, off.y - pad - b},
		(t_coords){total.x + 2 * (pad + b), total.y + 2 * (pad + b)},
		COL_FRAME);
	draw_rect(data, (t_coords){off.x - pad, off.y - pad},
		(t_coords){total.x + 2 * pad, total.y + 2 * pad}, COL_SEA_DARK);
}

static void	bigmap_cells(t_data *data, t_coords off, int tile)
{
	int	mx;
	int	my;
	int	color;
	int	gap;

	gap = (tile >= 10);
	my = -1;
	while (++my < data->map->m_height)
	{
		mx = -1;
		while (++mx < data->map->m_width)
		{
			color = map_cell_color(data, mx, my);
			if (color == COL_SEA)
				color = COL_SEA_DARK;
			draw_rect(data, (t_coords){off.x + mx * tile, off.y + my * tile},
				(t_coords){tile - gap, tile - gap}, color);
		}
	}
}

void	draw_bigmap(t_data *data)
{
	int			tile;
	t_coords	total;
	t_coords	off;
	int			arrow;

	tile = bigmap_tile(data);
	total.x = data->map->m_width * tile;
	total.y = data->map->m_height * tile;
	off.x = (SCREEN_WIDTH - total.x) / 2;
	off.y = (SCREEN_HEIGHT - total.y) / 2;
	bigmap_frame(data, off, total, tile);
	bigmap_cells(data, off, tile);
	arrow = tile * 0.8;
	if (arrow < 8)
		arrow = 8;
	draw_player_arrow(data, off.x + (int)(data->player.x * tile),
		off.y + (int)(data->player.y * tile), arrow);
}
