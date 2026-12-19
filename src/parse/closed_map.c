/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   closed_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 12:03:31 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/23 15:03:28 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static int	flood_fill_closed(char **map, int y, int x)
{
	int	width;
	int	height;

	width = line_len(map[0]);
	height = map_height(map);
	if (x < 0 || y < 0 || x >= width || y >= height || map[y][x] == '1'
		|| map[y][x] == 'V' || map[y][x] == '\n' || map[y][x] == '\0')
		return (0);
	if (map[y][x] != ' ')
		return (1);
	map[y][x] = 'V';
	return (flood_fill_closed(map, y, x + 1)
		|| flood_fill_closed(map, y, x - 1)
		|| flood_fill_closed(map, y + 1, x)
		|| flood_fill_closed(map, y - 1, x));
}

static t_coords	sea_coords(char **map)
{
	int			x;
	int			y;
	t_coords	coords;

	y = -1;
	while (map[++y])
	{
		x = -1;
		while (map[y][++x])
		{
			if (map[y][x] == ' ')
			{
				coords.y = y;
				coords.x = x;
				return (coords);
			}
		}
	}
	coords.y = -1;
	return (coords);
}

int	closed_map(t_data data)
{
	t_coords	coords;
	char		**map_expand;
	int			r_ff;

	map_expand = expand_map(*data.map);
	if (!map_expand)
		return (0);
	coords = sea_coords(map_expand);
	r_ff = 0;
	while (coords.y > -1 && r_ff == 0)
	{
		r_ff = flood_fill_closed(map_expand, coords.y, coords.x);
		coords = sea_coords(map_expand);
	}
	free_arr(map_expand);
	return (r_ff == 0);
}
