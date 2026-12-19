/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   settings.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	draw_hint(t_data *data, char *text)
{
	t_text	hint;

	hint.str = text;
	hint.pos = (t_coords){0, SCREEN_HEIGHT / 2 + 352};
	hint.color = 0xB8A27A;
	hint.font = &data->ui.font;
	draw_text_center(data, hint, SCREEN_WIDTH);
}

static void	draw_bind_row(t_data *data, int i)
{
	t_coords	p;
	char		name[16];

	if (data->ui.capture == i)
		ft_strlcpy(name, "PRESS A KEY", 16);
	else
		key_name(data->binds[i], name);
	ui_pos(BTN_BIND + i, &p);
	draw_label(data, bind_label(i), p.y);
	draw_button(data, name, BTN_BIND + i);
}

void	draw_settings(t_data *data)
{
	int		i;

	draw_slider(data, BTN_SLIDER, "Sensitivity");
	i = -1;
	while (++i < BIND_COUNT)
		draw_bind_row(data, i);
	draw_button(data, "Crosshair", BTN_CROSS_PAGE);
	draw_button(data, "Back", BTN_BACK);
	draw_hint(data, "Click a key to change it - ESC: back");
}
