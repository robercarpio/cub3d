/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_flat.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:00:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/13 10:00:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Fills one size x size block of the frame, clipped to the window */
static void	put_block(t_img *dst, t_coords p, int size, unsigned int col)
{
	unsigned int	*row;
	int				x;
	int				y;
	int				x1;
	int				y1;

	x1 = fmin(p.x + size, SCREEN_WIDTH);
	y1 = fmin(p.y + size, SCREEN_HEIGHT);
	y = fmax(p.y, 0) - 1;
	while (++y < y1)
	{
		row = (unsigned int *)(dst->addr + y * dst->line_length);
		x = fmax(p.x, 0) - 1;
		while (++x < x1)
			row[x] = col;
	}
}

/*
** Fast path for unrotated sprites with an integer scale: each sprite pixel
** becomes one block, transparent pixels cost almost nothing.
*/
void	draw_sprite_flat(t_data *data, t_sprite *s)
{
	t_coords		o;
	t_coords		p;
	unsigned int	col;
	int				sc;

	sc = (int)s->scale;
	o.x = (int)floor(s->x - s->px * sc + 0.5);
	o.y = (int)floor(s->y - s->py * sc + 0.5);
	p.y = -1;
	while (++p.y < s->img->height)
	{
		if (o.y + (p.y + 1) * sc <= 0 || o.y + p.y * sc >= SCREEN_HEIGHT)
			continue ;
		p.x = -1;
		while (++p.x < s->img->width)
		{
			col = *(unsigned int *)(s->img->addr + p.y * s->img->line_length
					+ p.x * (s->img->bpp / 8));
			if (!(col & 0xFF000000))
				put_block(&data->img, (t_coords){o.x + p.x * sc,
					o.y + p.y * sc}, sc, col);
		}
	}
}
