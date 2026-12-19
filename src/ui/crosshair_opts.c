/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   crosshair_opts.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	ch_color(int index)
{
	if (index == 1)
		return (0xFF3B30);
	if (index == 2)
		return (0x4CD964);
	if (index == 3)
		return (0xFFD60A);
	if (index == 4)
		return (0x32D2F5);
	if (index == 5)
		return (0xFF5FD2);
	return (0xFFFFFF);
}

char	*ch_color_name(int index)
{
	if (index == 1)
		return ("Red");
	if (index == 2)
		return ("Green");
	if (index == 3)
		return ("Yellow");
	if (index == 4)
		return ("Cyan");
	if (index == 5)
		return ("Pink");
	return ("White");
}

char	*ch_style_name(int index)
{
	if (index == 1)
		return ("Dot");
	if (index == 2)
		return ("Cross + dot");
	if (index == 3)
		return ("Circle");
	if (index == 4)
		return ("T-shape");
	return ("Cross");
}

/* Sky / sand box with the current crosshair in the middle */
static void	draw_preview(t_data *data)
{
	t_coords	p;

	p.x = (SCREEN_WIDTH - 340) / 2;
	p.y = SCREEN_HEIGHT / 2 + 70;
	draw_rect(data, (t_coords){p.x - 4, p.y - 4}, (t_coords){348, 168},
		COL_FRAME);
	draw_rect(data, p, (t_coords){340, 80}, data->map->ceiling_color);
	draw_rect(data, (t_coords){p.x, p.y + 80}, (t_coords){340, 80},
		data->map->floor_color);
	draw_crosshair(data, p.x + 170, p.y + 80);
}

void	draw_crosshair_page(t_data *data)
{
	t_coords	p;

	ui_pos(BTN_CH_STYLE, &p);
	draw_label(data, "Style", p.y);
	draw_button(data, ch_style_name(data->cross.style), BTN_CH_STYLE);
	ui_pos(BTN_CH_COLOR, &p);
	draw_label(data, "Color", p.y);
	draw_button(data, ch_color_name(data->cross.color), BTN_CH_COLOR);
	draw_rect(data, (t_coords){p.x + 16, p.y + 20}, (t_coords){24, 24},
		ch_color(data->cross.color));
	draw_slider(data, BTN_CH_SIZE, "Size");
	ui_pos(BTN_CH_OUTLINE, &p);
	draw_label(data, "Outline", p.y);
	if (data->cross.outline)
		draw_button(data, "On", BTN_CH_OUTLINE);
	else
		draw_button(data, "Off", BTN_CH_OUTLINE);
	draw_preview(data);
	draw_button(data, "Back", BTN_CH_BACK);
	draw_hint(data, "Click to change - ESC: back");
}
