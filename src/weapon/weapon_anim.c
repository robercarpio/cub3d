/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon_anim.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:40:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/11 18:40:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* 0 before a, 1 after b, smooth (ease in-out) in between */
double	span(double u, double a, double b)
{
	double	t;

	t = (u - a) / (b - a);
	if (t <= 0)
		return (0);
	if (t >= 1)
		return (1);
	return (t * t * (3 - 2 * t));
}

/* Kick that is 1 at time 'at' and fades out in 'len' seconds */
double	jolt(double u, double at, double len)
{
	double	t;

	if (u < at || u > at + len)
		return (0);
	t = 1 - (u - at) / len;
	return (t * t);
}

/* Ease out with a small overshoot past 1 before settling */
double	back_out(double t)
{
	if (t <= 0)
		return (0);
	if (t >= 1)
		return (1);
	t -= 1;
	return (1 + 2.70158 * t * t * t + 1.70158 * t * t);
}

/*
** Drawing the gun: it swings up from the bottom-right corner with the
** muzzle low, overshoots a bit, then the slide is racked (EQUIP_RACK).
*/
static void	equip_pose(t_weapon *w, t_sprite *s)
{
	double	e;
	double	k;

	e = 1 - back_out(w->equip_t / 0.5);
	s->x += 300 * e;
	s->y += 650 * e;
	s->angle -= 0.9 * e;
	if (w->equip_t >= EQUIP_RACK && w->equip_t < EQUIP_RACK + 0.08)
		s->img = &w->fire;
	k = jolt(w->equip_t, EQUIP_RACK + 0.08, 0.2);
	s->x -= 10 * k;
	s->y -= 8 * k;
	s->angle += 0.05 * k;
}

/*
** Normal 3/4 view, barrel aimed at the crosshair: walk bob, breathing,
** recoil (kicks back toward the bottom-right corner, muzzle flips up),
** drawing animation and lowering it when switching (holster_t).
*/
void	gun_pose(t_data *data, t_sprite *s)
{
	t_weapon	*w;
	double		k;

	w = &data->weapon;
	s->img = &w->idle;
	if (w->fire_t < 0.07)
		s->img = &w->fire;
	s->px = GUN_GRIP_X;
	s->py = GUN_GRIP_Y;
	s->scale = GUN_SCALE;
	bob_offset(w, &s->x, &s->y);
	s->x += GUN_SCREEN_X;
	s->y += GUN_SCREEN_Y;
	s->angle = cos(w->bob_phase) * 0.025 * w->bob_amp;
	k = jolt(w->fire_t, 0, 0.22);
	s->x += 16 * k;
	s->y += 6 * k;
	s->angle += 0.09 * k;
	if (w->equip_t < EQUIP_TIME)
		equip_pose(w, s);
	k = span(w->holster_t, 0, HOLSTER_TIME);
	s->y += 750 * k;
	s->angle -= 0.6 * k;
}
