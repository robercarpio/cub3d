/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fists.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:00:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/13 10:00:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Left click: shoot with the glock, punch with the fists */
void	weapon_attack(t_data *data)
{
	if (held_item(&data->weapon) == ITEM_GLOCK)
		weapon_fire(data);
	else if (held_item(&data->weapon) == ITEM_FISTS)
		weapon_punch(data);
}

/* Alternates right / left; a fist can't punch again until it is back */
void	weapon_punch(t_data *data)
{
	t_weapon	*w;
	int			h;

	w = &data->weapon;
	if (!can_act(w) || w->punch_t[!w->punch_hand] < PUNCH_GAP)
		return ;
	h = w->punch_hand;
	if (w->punch_t[h] < (double)PUNCH_FRAMES / PUNCH_FPS)
		return ;
	w->punch_t[h] = 0;
	w->punch_hand = !h;
}

/* h: 0 right, 1 left. Frame 0 is the guard, the rest the punch */
static void	draw_fist(t_data *data, int h, double dx, double dy)
{
	t_weapon	*w;
	t_sprite	s;
	int			f;

	w = &data->weapon;
	f = (int)(w->punch_t[h] * PUNCH_FPS);
	if (f < 0 || f >= PUNCH_FRAMES)
		f = 0;
	s.img = &w->fist[h][f];
	s.px = 0;
	s.py = 0;
	s.angle = 0;
	s.scale = GUN_SCALE;
	s.x = FIST_R_X0 * GUN_SCALE + dx;
	if (h)
		s.x = FIST_L_X0 * GUN_SCALE + dx;
	s.y = FIST_Y0 * GUN_SCALE + dy;
	draw_sprite(data, s);
}

/* Both fists; when drawn they rise one after the other. drop: holster */
void	draw_fists(t_data *data, double drop)
{
	t_weapon	*w;
	double		dx;
	double		dy;
	int			h;

	w = &data->weapon;
	bob_offset(w, &dx, &dy);
	h = -1;
	while (++h < 2)
		draw_fist(data, h, dx, dy + drop
			+ 650 * (1 - back_out((w->equip_t - 0.1 * h) / 0.35)));
}
