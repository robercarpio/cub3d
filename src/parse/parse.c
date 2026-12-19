/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 12:30:46 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/23 13:54:47 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static int	count_players(char **map)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = -1;
	while (map[++i])
	{
		j = -1;
		while (map[i][++j])
		{
			if (ft_strchr("NSEW", map[i][j]))
				count++;
		}
	}
	return (count);
}

int	parse(t_data data)
{
	if (!check_chars(data.map->map))
	{
		printf("Error: Invalid characters in the map.\n");
		return (0);
	}
	if (count_players(data.map->map) != 1)
	{
		printf("Error: The map must have exactly one player (N, S, E, W).\n");
		return (0);
	}
	if (!closed_map(data))
	{
		printf("mal\n");
		return (0);
	}
	printf("bien\n");
	return (1);
}
