/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   crosshair.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* pass 0 = black outline (1px bigger), pass 1 = crosshair color */
static void	ch_rect(t_data *data, int r[4], int pass)
{
	int	e;
	int	color;

	if (pass == 0 && !data->cross.outline)
		return ;
	e = (pass == 0);
	color = ch_color(data->cross.color);
	if (pass == 0)
		color = 0x000000;
	draw_rect(data, (t_coords){r[0] - e, r[1] - e},
		(t_coords){r[2] + 2 * e, r[3] + 2 * e}, color);
}

static void	draw_ring(t_data *data, t_coords c, int radius, int pass)
{
	int		x;
	int		y;
	double	d;
	double	limit;

	if (pass == 0 && !data->cross.outline)
		return ;
	limit = 1.0 + (pass == 0);
	y = -radius - 3;
	while (++y < radius + 3)
	{
		x = -radius - 3;
		while (++x < radius + 3)
		{
			d = fabs(hypot(x, y) - radius);
			if (d <= limit && pass == 0)
				my_mlx_pixel_put(&data->img, c.x + x, c.y + y, 0x000000);
			else if (d <= limit)
				my_mlx_pixel_put(&data->img, c.x + x, c.y + y,
					ch_color(data->cross.color));
		}
	}
}

/* dir: 0 up, 1 down, 2 left, 3 right */
static void	arm(t_data *data, t_coords c, int dir, int pass)
{
	int	r[4];
	int	len;
	int	gap;

	len = 3 + data->cross.size * 2;
	gap = 2 + data->cross.size / 2;
	r[0] = c.x - 1;
	r[1] = c.y - gap - len;
	r[2] = 2;
	r[3] = len;
	if (dir == 1)
		r[1] = c.y + gap;
	if (dir >= 2)
	{
		r[0] = c.x - gap - len;
		r[1] = c.y - 1;
		r[2] = len;
		r[3] = 2;
	}
	if (dir == 3)
		r[0] = c.x + gap;
	ch_rect(data, r, pass);
}

static void	draw_shapes(t_data *data, t_coords c, int pass)
{
	int	s;
	int	dir;

	s = data->cross.style;
	if (s == 3)
		draw_ring(data, c, 4 + data->cross.size * 2, pass);
	if (s == 0 || s == 2 || s == 4)
	{
		dir = -1;
		while (++dir < 4)
			if (!(s == 4 && dir == 0))
				arm(data, c, dir, pass);
	}
	if (s == 1 || s == 2 || s == 3)
		ch_rect(data, (int [4]){c.x - 1 - data->cross.size / 4,
			c.y - 1 - data->cross.size / 4, 2 + data->cross.size / 2,
			2 + data->cross.size / 2}, pass);
}

void	draw_crosshair(t_data *data, int cx, int cy)
{
	draw_shapes(data, (t_coords){cx, cy}, 0);
	draw_shapes(data, (t_coords){cx, cy}, 1);
}
