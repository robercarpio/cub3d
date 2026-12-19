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

int	init_textures(char **file, t_data *data)
{
	parse_textures(file, data);
	data->textures.paths[TEX_DOOR] = ft_strdup("img/island/door.xpm");
	return (load_textures(data));
}

/*
** Walks the header (textures, colors and empty lines, in any order) until
** the first line of the map. A repeated texture replaces the previous one.
*/
void	parse_textures(char **file, t_data *data)
{
	int	id;

	while (*file)
	{
		id = get_texture_id(*file);
		if (id != -1)
		{
			free(data->textures.paths[id]);
			data->textures.paths[id] = ft_strtrim(*file + 2, " \n");
		}
		else if (**file != 'F' && **file != 'C' && **file != '\n')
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

/*
** The renderer reads the walls and the door as TEX_WIDTH x TEX_HEIGHT.
*/
int	load_textures(t_data *data)
{
	t_img	*img;
	int		i;

	i = -1;
	while (++i < TEX_COUNT)
	{
		img = &data->textures.images[i];
		if (!data->textures.paths[i])
			printf("Error\nMissing wall texture (NO, SO, WE, EA)\n");
		if (!load_xpm(data, img, data->textures.paths[i]))
			return (0);
		if (img->width != TEX_WIDTH || img->height != TEX_HEIGHT)
		{
			printf("Error\nTexture must be %dx%d: %s\n", TEX_WIDTH,
				TEX_HEIGHT, data->textures.paths[i]);
			return (0);
		}
	}
	return (1);
}
