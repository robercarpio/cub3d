/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inventory.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:00:00 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/12/13 10:00:00 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	init_inventory(t_weapon *w)
{
	int	i;

	i = -1;
	while (++i < SLOT_COUNT)
		w->items[i] = ITEM_NONE;
	w->items[0] = ITEM_FISTS;
	w->items[1] = ITEM_GLOCK;
	w->slot = 1;
	w->next_slot = 1;
	w->ammo = MAG_SIZE;
	w->fire_t = 99;
	w->reload_t = -1;
	w->holster_t = -1;
	w->punch_t[0] = 99;
	w->punch_t[1] = 99;
}

int	held_item(t_weapon *w)
{
	return (w->items[w->slot]);
}

/* Nothing can be done while the item is being lowered or drawn */
int	can_act(t_weapon *w)
{
	if (w->holster_t >= 0)
		return (0);
	if (held_item(w) == ITEM_GLOCK)
		return (w->equip_t >= EQUIP_TIME);
	return (w->equip_t >= FIST_EQUIP);
}

/*
** Keys 1..5. The held item is lowered first (HOLSTER_TIME, instant for an
** empty slot), then the new one is drawn. A reload in progress is lost.
*/
void	select_slot(t_data *data, int slot)
{
	t_weapon	*w;

	w = &data->weapon;
	if (slot < 0 || slot >= SLOT_COUNT)
		return ;
	w->next_slot = slot;
	if (w->holster_t >= 0 || slot == w->slot)
		return ;
	w->reload_t = -1;
	w->holster_t = 0;
	if (held_item(w) == ITEM_NONE)
		w->holster_t = HOLSTER_TIME;
}

void	update_switch(t_weapon *w, double dt)
{
	w->fire_t += dt;
	w->equip_t += dt;
	w->punch_t[0] += dt;
	w->punch_t[1] += dt;
	if (w->holster_t < 0)
		return ;
	w->holster_t += dt;
	if (w->holster_t < HOLSTER_TIME)
		return ;
	w->slot = w->next_slot;
	w->holster_t = -1;
	w->equip_t = 0;
	w->fire_t = 99;
	w->punch_t[0] = 99;
	w->punch_t[1] = 99;
}
