/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon_draw.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:40:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/11 18:40:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Walk bob: side sway + one dip per step, plus a slow breathing motion */
void	bob_offset(t_weapon *w, double *dx, double *dy)
{
	*dx = cos(w->bob_phase) * 34 * w->bob_amp;
	*dy = fabs(sin(w->bob_phase)) * 28 * w->bob_amp
		+ sin(w->clock * 2.2) * 4;
}

/* Muzzle flash, drawn behind the gun so the slide covers its base */
static void	draw_flash(t_data *data, t_sprite *gun)
{
	t_sprite	f;
	double		p[2];

	sprite_point(gun, GUN_MUZZLE_X, GUN_MUZZLE_Y, p);
	f.img = &data->weapon.flash[data->weapon.flash_id];
	f.x = p[0];
	f.y = p[1];
	f.px = 20;
	f.py = 26;
	f.angle = gun->angle + FLASH_ANGLE;
	f.scale = FLASH_SCALE;
	draw_sprite(data, f);
}

/*
** Reload flipbook (gun tilted in the right hand, the left hand brings the
** new magazine and racks the slide), placed where it was rendered + bob.
*/
static void	draw_reload(t_data *data)
{
	t_weapon	*w;
	t_sprite	s;
	int			f;

	w = &data->weapon;
	f = (int)(w->reload_t * RELOAD_FPS);
	if (f >= RELOAD_FRAMES)
		f = RELOAD_FRAMES - 1;
	bob_offset(w, &s.x, &s.y);
	s.x += RELOAD_X0 * GUN_SCALE;
	s.y += RELOAD_Y0 * GUN_SCALE;
	s.img = &w->reload[f];
	s.px = 0;
	s.py = 0;
	s.angle = 0;
	s.scale = GUN_SCALE;
	draw_sprite(data, s);
}

static void	draw_glock(t_data *data)
{
	t_sprite	s;

	if (data->weapon.reload_t >= 0)
	{
		draw_reload(data);
		return ;
	}
	gun_pose(data, &s);
	if (data->weapon.fire_t < 0.06)
		draw_flash(data, &s);
	draw_sprite(data, s);
}

void	draw_weapon(t_data *data)
{
	t_weapon	*w;

	w = &data->weapon;
	if (held_item(w) == ITEM_GLOCK)
	{
		draw_glock(data);
		draw_ammo(data);
	}
	else if (held_item(w) == ITEM_FISTS)
		draw_fists(data, 750 * span(w->holster_t, 0, HOLSTER_TIME));
	draw_hotbar(data);
}
