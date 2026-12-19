/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:40:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/11 18:40:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Screen position of the image pixel (lx, ly) of the sprite */
void	sprite_point(t_sprite *s, double lx, double ly, double out[2])
{
	double	c;
	double	sn;

	c = cos(s->angle);
	sn = sin(s->angle);
	lx = (lx - s->px) * s->scale;
	ly = (ly - s->py) * s->scale;
	out[0] = s->x + lx * c - ly * sn;
	out[1] = s->y + lx * sn + ly * c;
}

/* Screen rectangle covered by the rotated sprite, clipped to the window */
static void	sprite_box(t_sprite *s, int box[4])
{
	double	p[2];
	double	b[4];
	int		i;

	b[0] = 1e9;
	b[1] = 1e9;
	b[2] = -1e9;
	b[3] = -1e9;
	i = -1;
	while (++i < 4)
	{
		sprite_point(s, (i % 2) * s->img->width,
			(i / 2) * s->img->height, p);
		b[0] = fmin(b[0], p[0]);
		b[1] = fmin(b[1], p[1]);
		b[2] = fmax(b[2], p[0]);
		b[3] = fmax(b[3], p[1]);
	}
	box[0] = fmax(0, floor(b[0]));
	box[1] = fmax(0, floor(b[1]));
	box[2] = fmin(SCREEN_WIDTH - 1, ceil(b[2]));
	box[3] = fmin(SCREEN_HEIGHT - 1, ceil(b[3]));
}

/* xpm "None" pixels come from mlx as 0xFF000000 (transparent) */
static unsigned int	texel(t_img *img, double lx, double ly)
{
	int	x;
	int	y;

	if (lx < 0 || ly < 0)
		return (0xFF000000);
	x = (int)lx;
	y = (int)ly;
	if (x >= img->width || y >= img->height)
		return (0xFF000000);
	return (*(unsigned int *)(img->addr + y * img->line_length
		+ x * (img->bpp / 8)));
}

/* Inverse mapping: every screen pixel picks its nearest sprite pixel */
static void	draw_row(t_data *data, t_sprite *s, int y, int box[4])
{
	double			d[2];
	double			cs[2];
	unsigned int	col;
	unsigned int	*row;
	int				x;

	cs[0] = cos(s->angle) / s->scale;
	cs[1] = sin(s->angle) / s->scale;
	row = (unsigned int *)(data->img.addr + y * data->img.line_length);
	d[1] = y + 0.5 - s->y;
	x = box[0] - 1;
	while (++x <= box[2])
	{
		d[0] = x + 0.5 - s->x;
		col = texel(s->img, d[0] * cs[0] + d[1] * cs[1] + s->px,
				-d[0] * cs[1] + d[1] * cs[0] + s->py);
		if (!(col & 0xFF000000))
			row[x] = col;
	}
}

void	draw_sprite(t_data *data, t_sprite s)
{
	int	box[4];
	int	y;

	if (!s.img || !s.img->addr)
		return ;
	if (s.angle == 0 && s.scale == floor(s.scale))
	{
		draw_sprite_flat(data, &s);
		return ;
	}
	sprite_box(&s, box);
	y = box[1] - 1;
	while (++y <= box[3])
		draw_row(data, &s, y, box);
}
