/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hotbar.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:00:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/13 10:00:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	frame_rect(t_data *data, t_coords p, int size, int color)
{
	draw_rect(data, p, (t_coords){size, 3}, color);
	draw_rect(data, (t_coords){p.x, p.y + size - 3}, (t_coords){size, 3},
		color);
	draw_rect(data, p, (t_coords){3, size}, color);
	draw_rect(data, (t_coords){p.x + size - 3, p.y}, (t_coords){3, size},
		color);
}

static void	draw_icon(t_data *data, t_img *icon, t_coords p)
{
	t_sprite	s;

	s.img = icon;
	s.px = icon->width / 2.0;
	s.py = icon->height / 2.0;
	s.x = p.x + SLOT_SIZE / 2;
	s.y = p.y + SLOT_SIZE / 2 + 8;
	s.angle = 0;
	s.scale = ICON_SCALE;
	draw_sprite(data, s);
}

static void	draw_slot(t_data *data, int i, t_coords p)
{
	t_weapon	*w;
	char		num[2];
	int			color;

	w = &data->weapon;
	darken_rect(data, p, (t_coords){SLOT_SIZE, SLOT_SIZE});
	color = COL_FRAME;
	if (i == w->next_slot)
		color = COL_UI_ACCENT;
	frame_rect(data, p, SLOT_SIZE, color);
	if (w->items[i] == ITEM_FISTS)
		draw_icon(data, &w->icon_fist, p);
	else if (w->items[i] == ITEM_GLOCK)
		draw_icon(data, &w->icon_glock, p);
	num[0] = '1' + i;
	num[1] = '\0';
	color = COL_UI_TEXT;
	if (i == w->next_slot)
		color = COL_UI_ACCENT;
	draw_text(data, (t_text){num, {p.x + 8, p.y + 2}, color,
		&data->ui.font});
}

/*
** 5 inventory slots in the bottom-left corner (out of the way of the
** weapon animations); the selected one is golden.
*/
void	draw_hotbar(t_data *data)
{
	t_coords	p;
	int			i;

	p.x = 24;
	p.y = SCREEN_HEIGHT - SLOT_SIZE - 24;
	i = -1;
	while (++i < SLOT_COUNT)
	{
		draw_slot(data, i, p);
		p.x += SLOT_SIZE + SLOT_GAP;
	}
}
