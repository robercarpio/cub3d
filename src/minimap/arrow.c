/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arrow.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 17:27:53 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 15:46:19 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub.h"

static int	edge(int *a, int *b, int x, int y)
{
	return ((x - b[0]) * (a[1] - b[1]) - (y - b[1]) * (a[0] - b[0]));
}

static void	fill_triangle(t_data *data, int p[3][2], int box[4], int color)
{
	int	x;
	int	y;
	int	d[3];

	y = box[2] - 1;
	while (++y <= box[3])
	{
		x = box[0] - 1;
		while (++x <= box[1])
		{
			d[0] = edge(p[0], p[1], x, y);
			d[1] = edge(p[1], p[2], x, y);
			d[2] = edge(p[2], p[0], x, y);
			if ((d[0] >= 0 && d[1] >= 0 && d[2] >= 0)
				|| (d[0] <= 0 && d[1] <= 0 && d[2] <= 0))
				my_mlx_pixel_put(&data->img, x, y, color);
		}
	}
}

static void	bounding_box(int p[3][2], int box[4])
{
	int	i;

	box[0] = p[0][0];
	box[1] = p[0][0];
	box[2] = p[0][1];
	box[3] = p[0][1];
	i = 0;
	while (++i < 3)
	{
		box[0] = fmin(box[0], p[i][0]);
		box[1] = fmax(box[1], p[i][0]);
		box[2] = fmin(box[2], p[i][1]);
		box[3] = fmax(box[3], p[i][1]);
	}
}

static void	arrow_shape(t_data *data, int c[2], double size, int color)
{
	int		p[3][2];
	int		box[4];
	double	dx;
	double	dy;

	dx = data->player.dir_x / hypot(data->player.dir_x, data->player.dir_y);
	dy = data->player.dir_y / hypot(data->player.dir_x, data->player.dir_y);
	p[0][0] = c[0] + dx * size;
	p[0][1] = c[1] + dy * size;
	p[1][0] = c[0] - dx * size * 0.6 - dy * size * 0.7;
	p[1][1] = c[1] - dy * size * 0.6 + dx * size * 0.7;
	p[2][0] = c[0] - dx * size * 0.6 + dy * size * 0.7;
	p[2][1] = c[1] - dy * size * 0.6 - dx * size * 0.7;
	bounding_box(p, box);
	fill_triangle(data, p, box, color);
}

/* Arrow pointing where the player looks, with a dark outline */
void	draw_player_arrow(t_data *data, int cx, int cy, int size)
{
	int	c[2];

	c[0] = cx;
	c[1] = cy;
	arrow_shape(data, c, size + 3, 0x000000);
	arrow_shape(data, c, size, COL_PLAYER);
}
