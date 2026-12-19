/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon_hud.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:40:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/11 18:40:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Writes n (0..99) at buf and returns how many chars were written */
static int	put_num(char *buf, int n)
{
	int	i;

	i = 0;
	if (n >= 10)
		buf[i++] = '0' + n / 10;
	buf[i++] = '0' + n % 10;
	return (i);
}

/* Above the counter: RELOADING, or how to reload when it is empty */
static void	draw_reload_hint(t_data *data)
{
	int	x;

	x = SCREEN_WIDTH - 60;
	if (data->weapon.reload_t >= 0)
		draw_text(data, (t_text){"RELOADING", {x - 180, SCREEN_HEIGHT - 190},
			COL_UI_ACCENT, &data->ui.font});
	else if (data->weapon.ammo == 0)
		draw_text(data, (t_text){"PRESS R TO RELOAD", {x - 340,
			SCREEN_HEIGHT - 190}, COL_UI_DANGER, &data->ui.font});
}

/* "12/17" in the bottom right corner, over a dark panel */
void	draw_ammo(t_data *data)
{
	char	buf[16];
	int		i;
	int		color;
	int		x;

	i = put_num(buf, data->weapon.ammo);
	buf[i++] = '/';
	i += put_num(buf + i, MAG_SIZE);
	buf[i] = '\0';
	color = COL_UI_TEXT;
	if (data->weapon.ammo == 0)
		color = COL_UI_DANGER;
	x = SCREEN_WIDTH - 60 - text_width(&data->ui.font_big, buf);
	darken_rect(data, (t_coords){x - 24, SCREEN_HEIGHT - 150},
		(t_coords){SCREEN_WIDTH - x, 126});
	draw_text(data, (t_text){"AMMO", {x, SCREEN_HEIGHT - 140},
		COL_UI_ACCENT, &data->ui.font});
	draw_text(data, (t_text){buf, {x, SCREEN_HEIGHT - 105}, color,
		&data->ui.font_big});
	draw_reload_hint(data);
}
