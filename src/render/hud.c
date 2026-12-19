/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Message with a dark panel behind; white pixels of the xpm are skipped */
static void	draw_door_msg(t_data *data, t_img *msg)
{
	t_coords		start;
	int				x;
	int				y;
	unsigned int	color;

	if (!msg->img)
		return ;
	start.x = (data->width - msg->width) / 2;
	start.y = (data->height - msg->height) / 2 + 140;
	darken_rect(data, (t_coords){start.x - 16, start.y - 8},
		(t_coords){msg->width + 32, msg->height + 16});
	y = -1;
	while (++y < msg->height)
	{
		x = -1;
		while (++x < msg->width)
		{
			color = *(unsigned int *)(msg->addr + (y * msg->line_length
						+ x * (msg->bpp / 8)));
			if ((color & 0x00FFFFFF) != 0x00FFFFFF)
				my_mlx_pixel_put(&data->img, start.x + x, start.y + y, color);
		}
	}
}

void	draw_hud(t_data *data)
{
	draw_weapon(data);
	if (data->can_open_door == DOOR_CLOSED)
		draw_door_msg(data, &data->msg_open);
	else if (data->can_open_door == DOOR_OPEN)
		draw_door_msg(data, &data->msg_close);
	if (!data->ui.paused && !data->show_bigmap)
		draw_crosshair(data, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
	draw_stamina_bar(data);
	if (data->show_bigmap)
		draw_bigmap(data);
	else
	{
		draw_minimap(data);
		draw_minimap_border(data);
		draw_minimap_player(data);
	}
	if (data->ui.paused)
		draw_pause_menu(data);
}
