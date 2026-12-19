/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   font.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/*
** Fonts are 16x6 grids with the ASCII chars 32..126, white on black.
** The gray level of each atlas pixel is used as alpha to blend the color.
*/
int	text_width(t_img *font, char *text)
{
	return ((font->width / 16) * ft_strlen(text));
}

static void	blend(unsigned int *dst, unsigned int color, unsigned int a)
{
	unsigned int	r;
	unsigned int	g;
	unsigned int	b;

	r = (((*dst >> 16) & 0xFF) * (255 - a) + ((color >> 16) & 0xFF) * a)
		/ 255;
	g = (((*dst >> 8) & 0xFF) * (255 - a) + ((color >> 8) & 0xFF) * a) / 255;
	b = ((*dst & 0xFF) * (255 - a) + (color & 0xFF) * a) / 255;
	*dst = (r << 16) | (g << 8) | b;
}

static void	draw_glyph(t_data *data, t_text *t, int c, int x0)
{
	t_coords		cell;
	t_coords		p;
	unsigned int	a;
	unsigned int	*src;

	cell.x = t->font->width / 16;
	cell.y = t->font->height / 6;
	src = (unsigned int *)t->font->addr;
	p.y = -1;
	while (++p.y < cell.y)
	{
		p.x = -1;
		while (++p.x < cell.x)
		{
			a = src[((c / 16) * cell.y + p.y) * (t->font->line_length / 4)
				+ (c % 16) * cell.x + p.x] & 0xFF;
			if (a > 0 && x0 + p.x >= 0 && x0 + p.x < SCREEN_WIDTH
				&& t->pos.y + p.y >= 0 && t->pos.y + p.y < SCREEN_HEIGHT)
				blend((unsigned int *)(data->img.addr + (t->pos.y + p.y)
						* data->img.line_length + (x0 + p.x) * 4),
					t->color, a);
		}
	}
}

void	draw_text(t_data *data, t_text t)
{
	int	i;
	int	cw;

	if (!t.font || !t.font->addr || !t.str)
		return ;
	cw = t.font->width / 16;
	i = -1;
	while (t.str[++i])
	{
		if (t.str[i] > 32 && t.str[i] < 127)
			draw_glyph(data, &t, t.str[i] - 32, t.pos.x + i * cw);
	}
}

/* Draws the text horizontally centered in [pos.x, pos.x + width] */
void	draw_text_center(t_data *data, t_text t, int width)
{
	if (!t.font || !t.font->addr)
		return ;
	t.pos.x += (width - text_width(t.font, t.str)) / 2;
	draw_text(data, t);
}
