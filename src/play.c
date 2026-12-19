/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   play.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 11:03:07 by rcarpio-cye       #+#    #+#             */
/*   Updated: 2026/02/26 13:19:46 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

// void	print_map(t_map map)
// {
// 	int	i;

// 	i = 0;
// 	while (map.map[i])
// 	{
// 		printf("%s", map.map[i]);
// 		i++;
// 	}
// }

// void	print_arr(char **arr)
// {
// 	int	i;

// 	i = 0;
// 	while (arr[i])
// 	{
// 		printf("%s", arr[i]);
// 		i++;
// 	}
// }

static void	start_window(t_data *data)
{
	data->win = mlx_new_window(data->mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "CUB3D");
	data->img.img = mlx_new_image(data->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	data->img.addr = mlx_get_data_addr(data->img.img, &data->img.bpp,
			&data->img.line_length, &data->img.endian);
	mlx_hook(data->win, 2, 1L << 0, key_press, data);
	mlx_hook(data->win, 3, 1L << 1, key_release, data);
	mlx_hook(data->win, 6, 1L << 6, mouse_move, data);
	mlx_hook(data->win, 4, 1L << 2, mouse_down, data);
	mlx_hook(data->win, 5, 1L << 3, mouse_up, data);
	mlx_hook(data->win, 17, 0, ft_exit, data);
	data->last_time = now_seconds();
	mlx_loop_hook(data->mlx, game_loop, data);
	mlx_mouse_hide(data->mlx, data->win);
	mlx_loop(data->mlx);
}

static void	init_settings(t_data *data)
{
	data->binds[BIND_FORWARD] = W;
	data->binds[BIND_BACK] = S;
	data->binds[BIND_LEFT] = A;
	data->binds[BIND_RIGHT] = D;
	data->binds[BIND_SPRINT] = KEY_SHIFT_L;
	data->sens = SENS_DEFAULT;
	data->cross.size = 5;
	data->cross.outline = 1;
	data->stamina.value = 1.0;
	data->ui.capture = -1;
	data->ui.hover = BTN_NONE;
}

/*
** Reads the .cub file: wall textures, colors and map. The map rows are
** copied, so the file can be released here.
*/
static int	load_file(t_data *data, char *route)
{
	char	**file;
	int		ok;

	file = file_to_arr(route);
	if (!file)
		return (0);
	ok = init_textures(file, data);
	data->map = ft_calloc(1, sizeof(t_map));
	if (data->map)
		*data->map = init_map(file);
	free_arr(file);
	return (ok && data->map && data->map->map);
}

int	ft_init(t_data *data, char *route)
{
	ft_bzero(data, sizeof(t_data));
	data->mlx = mlx_init();
	if (!data->mlx)
	{
		printf("Error\nCould not connect to the X server\n");
		return (0);
	}
	data->width = SCREEN_WIDTH;
	data->height = SCREEN_HEIGHT;
	data->keys = ft_calloc(MAX_KEYCODE, sizeof(int));
	if (!data->keys || !load_file(data, route) || !parse(*data))
		return (0);
	init_player(data);
	load_xpm(data, &data->msg_open, "img/island/msg_open.xpm");
	load_xpm(data, &data->msg_close, "img/island/msg_close.xpm");
	load_xpm(data, &data->floor_tex, "img/island/sand.xpm");
	load_xpm(data, &data->ui.font, "img/ui/font.xpm");
	load_xpm(data, &data->ui.font_big, "img/ui/font_big.xpm");
	init_weapon(data);
	init_settings(data);
	return (1);
}

void	play(char *route)
{
	t_data	data;

	if (!cub_file(route))
	{
		printf("Error!\nInvalid map file\nUsage: ./cub3d <map.cub>\n");
		return ;
	}
	if (ft_init(&data, route))
		start_window(&data);
	free_data(&data);
}
