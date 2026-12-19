/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   background.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 11:44:31 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/23 15:47:50 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Mix two colors: t = 0 -> a, t = 1 -> b */
static unsigned int	mix_color(unsigned int a, unsigned int b, double t)
{
	int	r;
	int	g;
	int	bl;

	r = ((a >> 16) & 0xFF) + (((int)((b >> 16) & 0xFF)
				- (int)((a >> 16) & 0xFF)) * t);
	g = ((a >> 8) & 0xFF) + (((int)((b >> 8) & 0xFF)
				- (int)((a >> 8) & 0xFF)) * t);
	bl = (a & 0xFF) + (((int)(b & 0xFF) - (int)(a & 0xFF)) * t);
	return ((r << 16) | (g << 8) | bl);
}

/* Tropical sky: the C color, deeper at the top and hazy at the horizon */
static void	draw_sky(t_data *data, unsigned int *frame, int pitch)
{
	unsigned int	top;
	unsigned int	horizon;
	unsigned int	color;
	int				x;
	int				y;

	top = mix_color(data->map->ceiling_color, 0x000000, 0.25);
	horizon = mix_color(data->map->ceiling_color, 0xFFFFFF, 0.55);
	y = -1;
	while (++y < data->height / 2)
	{
		color = mix_color(top, horizon, (double)y / (data->height / 2));
		x = -1;
		while (++x < data->width)
			frame[y * pitch + x] = color;
	}
}

void	draw_floor_ceiling(t_data *data)
{
	unsigned int	*frame;
	int				pitch;
	int				y;

	frame = (unsigned int *)data->img.addr;
	pitch = data->img.line_length / 4;
	draw_sky(data, frame, pitch);
	y = data->height / 2 - 1;
	while (++y < data->height)
		draw_sand_row(data, frame + y * pitch, y);
}
