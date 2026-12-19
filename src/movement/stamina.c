/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stamina.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/*
** Sprinting drains stamina; when it reaches 0 the player is exhausted and
** cannot sprint until it recovers to STAMINA_RECOVER. Stamina starts to
** refill STAMINA_DELAY seconds after the player stops sprinting.
** Returns the speed to use this frame.
*/
double	update_stamina(t_data *data, int moving, double dt)
{
	t_stamina	*st;
	int			wants;

	st = &data->stamina;
	wants = data->keys[data->binds[BIND_SPRINT]] && moving;
	if (st->exhausted && st->value >= STAMINA_RECOVER)
		st->exhausted = 0;
	st->running = wants && !st->exhausted && st->value > 0;
	if (st->running)
	{
		st->value -= dt / STAMINA_DRAIN;
		st->delay = STAMINA_DELAY;
		if (st->value <= 0)
		{
			st->value = 0;
			st->exhausted = 1;
		}
		return (RUN_SPEED);
	}
	if (st->delay > 0)
		st->delay -= dt;
	else
		st->value = fmin(1.0, st->value + dt / STAMINA_REGEN);
	return (MOVE_SPEED);
}

/* Always visible bar at the bottom center, labeled STAMINA */
void	draw_stamina_bar(t_data *data)
{
	t_coords	pos;
	int			w;
	int			color;

	w = 420;
	pos.x = (SCREEN_WIDTH - w) / 2 + 70;
	pos.y = SCREEN_HEIGHT - 64;
	color = COL_UI_ACCENT;
	if (data->stamina.exhausted)
		color = COL_UI_DANGER;
	else if (data->stamina.running)
		color = 0xFFE08A;
	draw_text(data, (t_text){"STAMINA", {pos.x - 160, pos.y - 9}, color,
		&data->ui.font});
	draw_rect(data, (t_coords){pos.x - 4, pos.y - 4},
		(t_coords){w + 8, 28}, COL_FRAME);
	draw_rect(data, pos, (t_coords){w, 20}, 0x3A2A1A);
	draw_rect(data, pos, (t_coords){(int)(w * data->stamina.value), 20},
		color);
	draw_rect(data, pos, (t_coords){(int)(w * data->stamina.value), 4},
		0xFFF4D0);
}
