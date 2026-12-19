/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 11:23:35 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 15:18:31 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	door_ray_init(t_data *data, t_dda_data *r)
{
	r->map_x = (int)data->player.x;
	r->map_y = (int)data->player.y;
	r->deltadist_x = fabs(1 / (data->player.dir_x + 1e-12));
	r->deltadist_y = fabs(1 / (data->player.dir_y + 1e-12));
	r->step_x = 1 - 2 * (data->player.dir_x < 0);
	r->step_y = 1 - 2 * (data->player.dir_y < 0);
	if (data->player.dir_x < 0)
		r->sidedist_x = (data->player.x - r->map_x) * r->deltadist_x;
	else
		r->sidedist_x = (r->map_x + 1.0 - data->player.x) * r->deltadist_x;
	if (data->player.dir_y < 0)
		r->sidedist_y = (data->player.y - r->map_y) * r->deltadist_y;
	else
		r->sidedist_y = (r->map_y + 1.0 - data->player.y) * r->deltadist_y;
}

static void	door_ray_step(t_dda_data *r)
{
	if (r->sidedist_x < r->sidedist_y)
	{
		r->sidedist_x += r->deltadist_x;
		r->map_x += r->step_x;
	}
	else
	{
		r->sidedist_y += r->deltadist_y;
		r->map_y += r->step_y;
	}
}

/*
** Walks the center ray (where the player is looking) cell by cell.
** Returns 1 if it reaches a door (open or closed) within DOOR_REACH
** before hitting a wall; the door cell is stored in *door.
*/
static int	find_facing_door(t_data *data, t_coords *door)
{
	t_dda_data	r;
	double		dist;
	char		c;

	door_ray_init(data, &r);
	while (1)
	{
		dist = fmin(r.sidedist_x, r.sidedist_y);
		if (dist > DOOR_REACH)
			return (0);
		door_ray_step(&r);
		c = map_cell(data, r.map_x, r.map_y);
		if (c == '1')
			return (0);
		if (c == 'D' || c == 'd')
			break ;
	}
	*door = (t_coords){r.map_x, r.map_y};
	return (1);
}

void	try_open_door(t_data *data)
{
	t_coords	d;

	if (!find_facing_door(data, &d))
		return ;
	if (data->map->map[d.y][d.x] == 'D')
		data->map->map[d.y][d.x] = 'd';
	else
		data->map->map[d.y][d.x] = 'D';
}

void	check_door_proximity(t_data *data)
{
	t_coords	d;

	data->can_open_door = DOOR_NONE;
	if (!find_facing_door(data, &d))
		return ;
	if (data->map->map[d.y][d.x] == 'D')
		data->can_open_door = DOOR_CLOSED;
	else
		data->can_open_door = DOOR_OPEN;
}
