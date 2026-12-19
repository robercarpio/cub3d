/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/22 09:54:08 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 14:50:17 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Map char at (x, y); anything outside the map counts as a wall */
char	map_cell(t_data *data, int x, int y)
{
	if (y < 0 || y >= data->map->m_height || !data->map->map[y])
		return ('1');
	if (x < 0 || x >= (int)ft_strlen(data->map->map[y]))
		return ('1');
	return (data->map->map[y][x]);
}

static int	is_walkable(t_data *data, double x, double y)
{
	int	map_x;
	int	map_y;

	map_x = (int)x;
	map_y = (int)y;
	if (map_y < 0 || map_y >= data->map->m_height)
		return (0);
	if (!data->map->map[map_y])
		return (0);
	if (map_x < 0 || map_x >= (int)ft_strlen(data->map->map[map_y]))
		return (0);
	if (data->map->map[map_y][map_x] == '1'
		|| data->map->map[map_y][map_x] == 'D')
		return (0);
	return (1);
}

static void	move_player(t_data *data, double move_x, double move_y)
{
	double	new_x;
	double	new_y;
	double	r;

	new_x = data->player.x + move_x;
	new_y = data->player.y + move_y;
	r = PLAYER_RADIUS;
	if (is_walkable(data, new_x - r, data->player.y - r)
		&& is_walkable(data, new_x + r, data->player.y - r)
		&& is_walkable(data, new_x - r, data->player.y + r)
		&& is_walkable(data, new_x + r, data->player.y + r))
	{
		data->player.x = new_x;
	}
	if (is_walkable(data, data->player.x - r, new_y - r)
		&& is_walkable(data, data->player.x + r, new_y - r)
		&& is_walkable(data, data->player.x - r, new_y + r)
		&& is_walkable(data, data->player.x + r, new_y + r))
	{
		data->player.y = new_y;
	}
}

/*
** forward: +1 (W) / -1 (S) / 0, strafe: +1 (D) / -1 (A) / 0.
** Both inputs are combined into one vector and normalized, so moving
** diagonally (W+D) has exactly the same speed as moving straight (W).
** dist is how far the player walks this frame (speed * frame time).
*/
void	move_by_input(t_data *data, double forward, double strafe,
			double dist)
{
	double	move_x;
	double	move_y;
	double	len;

	move_x = data->player.dir_x * forward - data->player.dir_y * strafe;
	move_y = data->player.dir_y * forward + data->player.dir_x * strafe;
	len = sqrt(move_x * move_x + move_y * move_y);
	if (len < 1e-9)
		return ;
	move_player(data, move_x / len * dist, move_y / len * dist);
}

void	rotate_player(t_data *data, double angle)
{
	double	old_dir_x;
	double	old_plane_x;
	double	cos_angle;
	double	sin_angle;

	cos_angle = cos(angle);
	sin_angle = sin(angle);
	old_dir_x = data->player.dir_x;
	old_plane_x = data->player.plane_x;
	data->player.dir_x = data->player.dir_x * cos_angle
		- data->player.dir_y * sin_angle;
	data->player.dir_y = old_dir_x * sin_angle
		+ data->player.dir_y * cos_angle;
	data->player.plane_x = data->player.plane_x * cos_angle
		- data->player.plane_y * sin_angle;
	data->player.plane_y = old_plane_x * sin_angle
		+ data->player.plane_y * cos_angle;
}
