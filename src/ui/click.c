/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   click.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	option_click(t_data *data, int id, int x)
{
	if (id >= BTN_BIND && id < BTN_BIND + BIND_COUNT)
		data->ui.capture = id - BTN_BIND;
	else if (id == BTN_SLIDER || id == BTN_CH_SIZE)
	{
		data->ui.dragging = id;
		set_slider_from_mouse(data, id, x);
	}
	else if (id == BTN_CH_STYLE)
		data->cross.style = (data->cross.style + 1) % CH_STYLES;
	else if (id == BTN_CH_COLOR)
		data->cross.color = (data->cross.color + 1) % CH_COLORS;
	else if (id == BTN_CH_OUTLINE)
		data->cross.outline = !data->cross.outline;
}

void	menu_click(t_data *data, int id, int x)
{
	data->ui.capture = -1;
	if (id == BTN_RESUME)
		close_pause(data);
	else if (id == BTN_SETTINGS || id == BTN_CH_BACK)
		data->ui.page = PAGE_SETTINGS;
	else if (id == BTN_LEAVE)
		ft_exit(data);
	else if (id == BTN_BACK)
		data->ui.page = PAGE_MAIN;
	else if (id == BTN_CROSS_PAGE)
		data->ui.page = PAGE_CROSSHAIR;
	else
		option_click(data, id, x);
}
