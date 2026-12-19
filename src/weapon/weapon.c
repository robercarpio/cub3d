/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:40:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/11 18:40:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Loads prefix00.xpm, prefix01.xpm ... into imgs */
static void	load_frames(t_data *data, t_img *imgs, char *prefix, int count)
{
	char	path[64];
	int		len;
	int		i;

	i = -1;
	while (++i < count)
	{
		len = ft_strlcpy(path, prefix, sizeof(path));
		path[len] = '0' + i / 10;
		path[len + 1] = '0' + i % 10;
		path[len + 2] = '\0';
		ft_strlcat(path, ".xpm", sizeof(path));
		load_xpm(data, &imgs[i], path);
	}
}

void	init_weapon(t_data *data)
{
	t_weapon	*w;

	w = &data->weapon;
	load_xpm(data, &w->idle, "img/weapon/glock_idle.xpm");
	load_xpm(data, &w->fire, "img/weapon/glock_fire.xpm");
	load_xpm(data, &w->flash[0], "img/weapon/glock_flash0.xpm");
	load_xpm(data, &w->flash[1], "img/weapon/glock_flash1.xpm");
	load_xpm(data, &w->icon_glock, "img/weapon/icon_glock.xpm");
	load_xpm(data, &w->icon_fist, "img/weapon/icon_fist.xpm");
	load_frames(data, w->reload, "img/weapon/reload_", RELOAD_FRAMES);
	load_frames(data, w->fist[0], "img/weapon/fist_r_", PUNCH_FRAMES);
	load_frames(data, w->fist[1], "img/weapon/fist_l_", PUNCH_FRAMES);
	init_inventory(w);
}

void	weapon_reload(t_data *data)
{
	t_weapon	*w;

	w = &data->weapon;
	if (held_item(w) != ITEM_GLOCK || !can_act(w)
		|| w->reload_t >= 0 || w->ammo == MAG_SIZE)
		return ;
	w->reload_t = 0;
}

/* Semi-automatic: one shot per click. Empty magazine -> reload */
void	weapon_fire(t_data *data)
{
	t_weapon	*w;

	w = &data->weapon;
	if (!can_act(w) || w->reload_t >= 0 || w->fire_t < FIRE_DELAY)
		return ;
	if (w->ammo <= 0)
	{
		weapon_reload(data);
		return ;
	}
	w->ammo--;
	w->fire_t = 0;
	w->flash_id = !w->flash_id;
}

/*
** moved: distance walked this frame. Each BOB_STEP tiles is one step,
** i.e. half a turn of bob_phase (one dip of the view model per step).
*/
void	update_weapon(t_data *data, double moved, double dt)
{
	t_weapon	*w;
	double		target;
	double		prev;

	w = &data->weapon;
	w->clock += dt;
	w->bob_phase += moved * M_PI / BOB_STEP;
	target = 0;
	if (moved > 1e-6)
		target = 1.0 + 0.6 * data->stamina.running;
	w->bob_amp += (target - w->bob_amp) * fmin(1.0, dt * 8);
	update_switch(w, dt);
	if (w->reload_t < 0)
		return ;
	prev = w->reload_t;
	w->reload_t += dt;
	if (prev < RL_INSERT && w->reload_t >= RL_INSERT)
		w->ammo = MAG_SIZE;
	if (w->reload_t >= RELOAD_TIME)
		w->reload_t = -1;
}
