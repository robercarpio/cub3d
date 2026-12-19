/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static int	inside(int id, int x, int y)
{
	t_coords	p;

	ui_pos(id, &p);
	return (x >= p.x && x < p.x + button_width(id)
		&& y >= p.y && y < p.y + BTN_H);
}

/* First button with id in [from, to] under (x, y), or BTN_NONE */
static int	hit_range(int from, int to, int x, int y)
{
	while (from <= to)
	{
		if (inside(from, x, y))
			return (from);
		from++;
	}
	return (BTN_NONE);
}

int	menu_button_at(t_data *data, int x, int y)
{
	int	id;

	if (data->ui.page == PAGE_MAIN)
		return (hit_range(BTN_RESUME, BTN_LEAVE, x, y));
	if (data->ui.page == PAGE_CROSSHAIR)
		return (hit_range(BTN_CH_STYLE, BTN_CH_BACK, x, y));
	id = hit_range(BTN_SLIDER, BTN_CROSS_PAGE, x, y);
	if (id == BTN_NONE)
		id = hit_range(BTN_BIND, BTN_BIND + BIND_COUNT - 1, x, y);
	return (id);
}
