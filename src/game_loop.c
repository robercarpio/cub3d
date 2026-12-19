/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 11:03:07 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/02/26 13:19:46 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double	now_seconds(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

static void	update_player(t_data *data, double dt)
{
	int		fwd;
	int		str;
	double	speed;
	double	old_x;
	double	old_y;

	fwd = data->keys[data->binds[BIND_FORWARD]]
		- data->keys[data->binds[BIND_BACK]];
	str = data->keys[data->binds[BIND_RIGHT]]
		- data->keys[data->binds[BIND_LEFT]];
	speed = update_stamina(data, fwd || str, dt);
	old_x = data->player.x;
	old_y = data->player.y;
	move_by_input(data, fwd, str, speed * dt);
	update_weapon(data, hypot(data->player.x - old_x,
			data->player.y - old_y), dt);
	if (data->keys[KEY_LEFT])
		rotate_player(data, -ROT_SPEED * dt);
	if (data->keys[KEY_RIGHT])
		rotate_player(data, ROT_SPEED * dt);
	check_door_proximity(data);
}

/*
** Movement is scaled by the real frame time (dt), so the speed is the
** same no matter how many FPS the machine gets. While the pause menu is
** open the world is frozen (only drawn).
*/
int	game_loop(t_data *data)
{
	double	now;
	double	dt;

	now = now_seconds();
	dt = now - data->last_time;
	data->last_time = now;
	if (dt > 0.05)
		dt = 0.05;
	if (!data->ui.paused)
		update_player(data, dt);
	ft_render_frame(data);
	return (0);
}
