/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pause.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	open_pause(t_data *data)
{
	data->ui.paused = 1;
	data->ui.page = PAGE_MAIN;
	data->ui.capture = -1;
	data->ui.dragging = 0;
	data->ui.hover = BTN_NONE;
	ft_bzero(data->keys, MAX_KEYCODE * sizeof(int));
	data->show_bigmap = 0;
	mlx_mouse_show(data->mlx, data->win);
}

void	close_pause(t_data *data)
{
	data->ui.paused = 0;
	data->ui.capture = -1;
	data->ui.dragging = 0;
	ft_bzero(data->keys, MAX_KEYCODE * sizeof(int));
	mlx_mouse_move(data->mlx, data->win, SCREEN_WIDTH / 2,
		SCREEN_HEIGHT / 2);
	mlx_mouse_hide(data->mlx, data->win);
}

/* Keys while paused: rebind capture, or ESC to go back / resume */
void	menu_key(t_data *data, int key)
{
	if (data->ui.capture >= 0)
	{
		if (key != ESC)
			data->binds[data->ui.capture] = key;
		data->ui.capture = -1;
		return ;
	}
	if (key != ESC)
		return ;
	if (data->ui.page == PAGE_CROSSHAIR)
		data->ui.page = PAGE_SETTINGS;
	else if (data->ui.page == PAGE_SETTINGS)
		data->ui.page = PAGE_MAIN;
	else
		close_pause(data);
}

int	mouse_down(int button, int x, int y, t_data *data)
{
	int	id;

	if (!data->ui.paused)
	{
		if (button == 1)
			weapon_attack(data);
		return (0);
	}
	if (button != 1)
		return (0);
	id = menu_button_at(data, x, y);
	menu_click(data, id, x);
	data->ui.hover = menu_button_at(data, x, y);
	return (0);
}

int	mouse_up(int button, int x, int y, t_data *data)
{
	(void)x;
	(void)y;
	if (button == 1)
		data->ui.dragging = 0;
	return (0);
}
