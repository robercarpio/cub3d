/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   layout.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static int	settings_pos(int id, t_coords *p)
{
	if (id == BTN_SLIDER || (id >= BTN_BIND && id < BTN_BIND + BIND_COUNT))
	{
		p->x = SCREEN_WIDTH / 2 + 40;
		p->y = SCREEN_HEIGHT / 2 - 245;
		if (id != BTN_SLIDER)
			p->y = SCREEN_HEIGHT / 2 - 170 + (id - BTN_BIND) * 72;
		return (1);
	}
	if (id == BTN_CROSS_PAGE)
		p->y = SCREEN_HEIGHT / 2 + 200;
	else if (id == BTN_BACK || id == BTN_CH_BACK)
		p->y = SCREEN_HEIGHT / 2 + 280;
	else
		return (0);
	return (1);
}

/* Top-left corner of every menu element, by button id */
void	ui_pos(int id, t_coords *p)
{
	p->x = (SCREEN_WIDTH - BTN_W) / 2;
	p->y = 0;
	if (id >= BTN_RESUME && id <= BTN_LEAVE)
		p->y = SCREEN_HEIGHT / 2 - 70 + (id - BTN_RESUME) * (BTN_H + 24);
	else if (settings_pos(id, p))
		return ;
	else if (id >= BTN_CH_STYLE && id <= BTN_CH_OUTLINE)
	{
		p->x = SCREEN_WIDTH / 2 + 40;
		p->y = SCREEN_HEIGHT / 2 - 245 + (id - BTN_CH_STYLE) * 75;
	}
}

int	button_width(int id)
{
	if ((id >= BTN_BIND && id < BTN_BIND + BIND_COUNT) || id == BTN_SLIDER
		|| (id >= BTN_CH_STYLE && id <= BTN_CH_OUTLINE))
		return (300);
	return (BTN_W);
}
