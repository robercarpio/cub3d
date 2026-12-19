/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 10:44:11 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 13:56:04 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	ft_exit(t_data *data)
{
	free_data(data);
	exit(EXIT_SUCCESS);
	return (0);
}

int	main(int argc, char *argv[])
{
	if (argc == 2)
		play(argv[1]);
	else
		printf("Error!\nInvalid map file\nUsage: ./cub3d <map.cub>\n");
	return (0);
}
