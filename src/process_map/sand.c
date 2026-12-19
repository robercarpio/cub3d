/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sand.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 11:44:31 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/23 15:47:50 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/*
** Per row: lut[v] = F color * (v / 225) * fog, so each pixel is just
** one texture read + one table read (no float math per pixel).
*/
static void	build_row_lut(unsigned int f, double k, unsigned int *lut)
{
	int		v;
	double	m;

	v = -1;
	while (++v < 256)
	{
		m = v / 225.0 * k;
		lut[v] = ((unsigned int)fmin(((f >> 16) & 0xFF) * m, 255) << 16)
			| ((unsigned int)fmin(((f >> 8) & 0xFF) * m, 255) << 8)
			| (unsigned int)fmin((f & 0xFF) * m, 255);
	}
}

/* pos/step in 16.16 fixed point; texture coords = low 16 bits scaled */
static void	fill_sand_row(t_data *data, unsigned int *row, long fx[4],
	unsigned int *lut)
{
	unsigned int	*tex;
	int				pitch;
	int				x;

	tex = (unsigned int *)data->floor_tex.addr;
	pitch = data->floor_tex.line_length / 4;
	x = -1;
	while (++x < data->width)
	{
		row[x] = lut[tex[((fx[1] >> 10) & (TEX_HEIGHT - 1)) * pitch
			+ ((fx[0] >> 10) & (TEX_WIDTH - 1))] & 0xFF];
		fx[0] += fx[2];
		fx[1] += fx[3];
	}
}

void	draw_sand_row(t_data *data, unsigned int *row, int y)
{
	double			dist;
	long			fx[4];
	unsigned int	lut[256];
	int				x;

	dist = (0.5 * data->height) / (y - data->height / 2 + 1);
	fx[0] = (long)((data->player.x + dist
				* (data->player.dir_x - data->player.plane_x)) * 65536.0);
	fx[1] = (long)((data->player.y + dist
				* (data->player.dir_y - data->player.plane_y)) * 65536.0);
	fx[2] = (long)(dist * 2 * data->player.plane_x / data->width * 65536.0);
	fx[3] = (long)(dist * 2 * data->player.plane_y / data->width * 65536.0);
	if (!data->floor_tex.addr)
	{
		x = -1;
		while (++x < data->width)
			row[x] = data->map->floor_color;
		return ;
	}
	build_row_lut(data->map->floor_color,
		1.0 - fmin(dist, 20.0) / 20.0 * 0.35, lut);
	fill_sand_row(data, row, fx, lut);
}
