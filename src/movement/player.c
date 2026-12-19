/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 11:23:35 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 15:18:31 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/*
** The camera plane is the direction rotated 90 degrees clockwise, scaled
** by 0.66 (field of view).
*/
static void	set_direction(t_player *p, char c)
{
	p->dir_x = (c == 'E') - (c == 'W');
	p->dir_y = (c == 'S') - (c == 'N');
	p->plane_x = -p->dir_y * 0.66;
	p->plane_y = p->dir_x * 0.66;
}

void	init_player(t_data *data)
{
	int	x;
	int	y;

	y = -1;
	while (data->map->map[++y])
	{
		x = -1;
		while (data->map->map[y][++x])
		{
			if (ft_strchr("NSEW", data->map->map[y][x]))
			{
				data->player.x = x + 0.5;
				data->player.y = y + 0.5;
				set_direction(&data->player, data->map->map[y][x]);
				data->map->map[y][x] = '0';
				return ;
			}
		}
	}
}
