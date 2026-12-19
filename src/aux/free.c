/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 10:52:15 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/24 14:44:11 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	free_arr(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = -1;
	while (arr[++i])
		free(arr[i]);
	free(arr);
}

static void	destroy_imgs(t_data *data, t_img *imgs, int count)
{
	while (--count >= 0)
	{
		if (imgs[count].img)
			mlx_destroy_image(data->mlx, imgs[count].img);
		imgs[count].img = NULL;
	}
}

static void	free_images(t_data *data)
{
	destroy_imgs(data, data->textures.images, TEX_COUNT);
	destroy_imgs(data, &data->img, 1);
	destroy_imgs(data, &data->msg_open, 1);
	destroy_imgs(data, &data->msg_close, 1);
	destroy_imgs(data, &data->floor_tex, 1);
	destroy_imgs(data, &data->ui.font, 1);
	destroy_imgs(data, &data->ui.font_big, 1);
	destroy_imgs(data, &data->weapon.idle, 1);
	destroy_imgs(data, &data->weapon.fire, 1);
	destroy_imgs(data, data->weapon.flash, 2);
	destroy_imgs(data, data->weapon.reload, RELOAD_FRAMES);
	destroy_imgs(data, data->weapon.fist[0], PUNCH_FRAMES);
	destroy_imgs(data, data->weapon.fist[1], PUNCH_FRAMES);
	destroy_imgs(data, &data->weapon.icon_glock, 1);
	destroy_imgs(data, &data->weapon.icon_fist, 1);
}

/*
** Releases everything data owns (data itself lives in the stack of play).
*/
void	free_data(t_data *data)
{
	int	i;

	i = -1;
	while (++i < TEX_COUNT)
		free(data->textures.paths[i]);
	free(data->keys);
	if (data->map)
		free_arr(data->map->map);
	free(data->map);
	if (!data->mlx)
		return ;
	free_images(data);
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_display(data->mlx);
	free(data->mlx);
}
