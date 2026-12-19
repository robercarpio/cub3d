/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 17:27:53 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 15:46:19 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub.h"

void	draw_rect(t_data *data, t_coords pos, t_coords size, int color)
{
	int	x;
	int	y;

	y = -1;
	while (++y < size.y)
	{
		x = -1;
		while (++x < size.x)
			my_mlx_pixel_put(&data->img, pos.x + x, pos.y + y, color);
	}
}

/* Halves the brightness of everything inside the rectangle */
void	darken_rect(t_data *data, t_coords pos, t_coords size)
{
	unsigned int	*px;
	int				x;
	int				y;

	y = pos.y - 1;
	while (++y < pos.y + size.y)
	{
		if (y < 0 || y >= SCREEN_HEIGHT)
			continue ;
		x = pos.x - 1;
		while (++x < pos.x + size.x)
		{
			if (x < 0 || x >= SCREEN_WIDTH)
				continue ;
			px = (unsigned int *)(data->img.addr + y * data->img.line_length
					+ x * (data->img.bpp / 8));
			*px = (*px >> 1) & 0x7F7F7F;
		}
	}
}

/* Color of a map cell with the island palette; anything outside is sea */
int	map_cell_color(t_data *data, int map_x, int map_y)
{
	char	c;

	if (map_y < 0 || map_y >= data->map->m_height || map_x < 0
		|| !data->map->map[map_y]
		|| map_x >= (int)ft_strlen(data->map->map[map_y]))
		return (COL_SEA);
	c = data->map->map[map_y][map_x];
	return (char_color(c));
}

int	char_color(char c)
{
	if (c == '1')
		return (COL_WALL);
	if (c == 'D')
		return (COL_DOOR);
	if (c == 'd')
		return (COL_DOOR_OPEN);
	if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
		return (COL_SAND);
	return (COL_SEA);
}
