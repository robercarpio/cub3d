/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 17:27:53 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 15:46:19 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub.h"

void	my_mlx_pixel_put(t_img *img, int x, int y, unsigned int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
		return ;
	dst = img->addr + (y * img->line_length + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

void	draw_minimap_border(t_data *data)
{
	int	b;

	b = 4;
	draw_rect(data, (t_coords){MINIMAP_X - b, MINIMAP_Y - b},
		(t_coords){MINIMAP_SIZE + 2 * b, b}, COL_FRAME);
	draw_rect(data, (t_coords){MINIMAP_X - b, MINIMAP_Y + MINIMAP_SIZE},
		(t_coords){MINIMAP_SIZE + 2 * b, b}, COL_FRAME);
	draw_rect(data, (t_coords){MINIMAP_X - b, MINIMAP_Y},
		(t_coords){b, MINIMAP_SIZE}, COL_FRAME);
	draw_rect(data, (t_coords){MINIMAP_X + MINIMAP_SIZE, MINIMAP_Y},
		(t_coords){b, MINIMAP_SIZE}, COL_FRAME);
}

static void	minimap_row(t_data *data, unsigned int *dst, int my, double wx0)
{
	int		x;
	int		mx;
	int		len;
	char	*row;

	row = NULL;
	len = 0;
	if (my >= 0 && my < data->map->m_height && data->map->map[my])
	{
		row = data->map->map[my];
		len = ft_strlen(row);
	}
	x = -1;
	while (++x < MINIMAP_SIZE)
	{
		mx = (int)floor(wx0 + (double)x / MINIMAP_TILE_SIZE);
		if (!row || mx < 0 || mx >= len)
			dst[x] = COL_SEA;
		else
			dst[x] = char_color(row[mx]);
	}
}

/*
** The minimap scrolls smoothly with the player (sub-tile offset), and the
** player arrow stays fixed at its center.
*/
void	draw_minimap(t_data *data)
{
	unsigned int	*frame;
	int				pitch;
	int				y;
	double			wy;
	double			wx0;

	frame = (unsigned int *)data->img.addr;
	pitch = data->img.line_length / 4;
	wx0 = data->player.x - (MINIMAP_SIZE / 2.0) / MINIMAP_TILE_SIZE;
	y = -1;
	while (++y < MINIMAP_SIZE)
	{
		wy = data->player.y + (y - MINIMAP_SIZE / 2.0) / MINIMAP_TILE_SIZE;
		minimap_row(data, frame + (MINIMAP_Y + y) * pitch + MINIMAP_X,
			(int)floor(wy), wx0);
	}
}

void	draw_minimap_player(t_data *data)
{
	draw_player_arrow(data, MINIMAP_X + MINIMAP_SIZE / 2,
		MINIMAP_Y + MINIMAP_SIZE / 2, 12);
}
