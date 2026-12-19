/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inputs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamaratr <mamaratr@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 12:49:21 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/23 11:12:28 by mamaratr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub.h"

int	key_press(int key, t_data *data)
{
	if (data->ui.paused)
	{
		menu_key(data, key);
		return (0);
	}
	if (key == ESC)
	{
		open_pause(data);
		return (0);
	}
	if (key == TAB_KEY)
		data->show_bigmap = 1;
	if (key == KEY_E)
		try_open_door(data);
	if (key == KEY_R)
		weapon_reload(data);
	if (key >= KEY_1 && key < KEY_1 + SLOT_COUNT)
		select_slot(data, key - KEY_1);
	if (key >= 0 && key < MAX_KEYCODE)
		data->keys[key] = 1;
	return (0);
}

int	key_release(int key, t_data *data)
{
	if (key == TAB_KEY)
		data->show_bigmap = 0;
	if (key >= 0 && key < MAX_KEYCODE)
		data->keys[key] = 0;
	return (0);
}

/* Paused: the cursor is free (hover / slider). Playing: mouse look. */
int	mouse_move(int x, int y, t_data *data)
{
	int	center_x;

	if (data->ui.paused)
	{
		data->ui.mouse_x = x;
		data->ui.mouse_y = y;
		data->ui.hover = menu_button_at(data, x, y);
		if (data->ui.dragging)
			set_slider_from_mouse(data, data->ui.dragging, x);
		return (0);
	}
	center_x = SCREEN_WIDTH / 2;
	if (x == center_x && y == SCREEN_HEIGHT / 2)
		return (0);
	rotate_player(data, (x - center_x) * data->sens * SENS_UNIT);
	mlx_mouse_move(data->mlx, data->win, center_x, SCREEN_HEIGHT / 2);
	return (0);
}
