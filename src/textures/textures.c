/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamaratr <mamaratr@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 15:47:00 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/23 11:22:43 by mamaratr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	init_textures(char **file, t_data *data)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		data->textures.paths[i] = NULL;
		i++;
	}
	parse_textures(file, data);
	data->textures.paths[TEX_DOOR] = "img/island/door.xpm";
	load_textures(data);
}

void	parse_textures(char **file, t_data *data)
{
	int	id;

	while (*file)
	{
		id = get_texture_id(*file);
		if (id != -1)
			data->textures.paths[id] = ft_strtrim(*file + 2, " \n");
		else
			break ;
		file++;
	}
}

int	load_xpm(t_data *data, t_img *img, char *path)
{
	img->img = NULL;
	img->addr = NULL;
	if (!path)
		return (0);
	img->img = mlx_xpm_file_to_image(data->mlx, path,
			&img->width, &img->height);
	if (!img->img)
	{
		printf("Error\nCould not load texture: %s\n", path);
		return (0);
	}
	img->addr = mlx_get_data_addr(img->img, &img->bpp,
			&img->line_length, &img->endian);
	return (1);
}

void	load_textures(t_data *data)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		load_xpm(data, &data->textures.images[i], data->textures.paths[i]);
		i++;
	}
}
