/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 10:44:59 by mamaratr          #+#    #+#             */
/*   Updated: 2026/02/24 14:58:18 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB_H
# define CUB_H

# include "structs.h"
# include "../mlx/mlx.h"

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

int		ft_init(t_data *data, char *route);
void	play(char *route);
// void	print_arr(char **arr);
// void	print_map(t_map map);

//GNL
char	*get_next_line(int fd);
int		ft_indexof(char *str, char c);
char	*ft_aux(char **stg);
char	*fbreturn(char *buffer, int rd, char **stg);

//PARSE
int		only_chars_allow(char *str, char *allow);
int		check_chars(char **map);
int		parse(t_data data);
int		cub_file(char *str);
char	**expand_map(t_map map);
int		closed_map(t_data data);

//PROCESS MAP
int		get_texture_id(char *str);
//int		is_texture(char *str);
void	skip_textures(char	***file, t_map *map);
t_map	init_map(char **file);
//t_texture init_textures(char **file);

//AUX
int		map_height(char **map);
int		map_width(char **map);
int		file_height(char *route);
char	**file_to_arr(char *route);
char	**allocate_map(char **map);
char	*fill_str(char c, int width);
int		line_len(char *str);

//INPUTS
int		ft_exit(t_data *data);
int		key_press(int key, t_data *data);
int		key_release(int key, t_data *data);
int		mouse_move(int x, int y, t_data *data);

//MOVEMENT
void	init_player(t_data *data);
void	move_by_input(t_data *data, double forward, double strafe,
			double dist);
void	rotate_player(t_data *data, double angle);
char	map_cell(t_data *data, int x, int y);
void	try_open_door(t_data *data);
void	check_door_proximity(t_data *data);

void	my_mlx_pixel_put(t_img *img, int x, int y, unsigned int color);
void	draw_minimap_player(t_data *data);
void	draw_player_arrow(t_data *data, int cx, int cy, int size);
void	draw_rect(t_data *data, t_coords pos, t_coords size, int color);
void	darken_rect(t_data *data, t_coords pos, t_coords size);
int		map_cell_color(t_data *data, int map_x, int map_y);
int		char_color(char c);
void	draw_minimap_border(t_data *data);
void	draw_floor_ceiling(t_data *data);
void	draw_sand_row(t_data *data, unsigned int *row, int y);
void	draw_minimap(t_data *data);
void	draw_bigmap(t_data *data);

//DDA
void	reset_dda_data(t_dda_data *dda);
void	init_ray(t_data *data, int x);
void	init_step_and_side(t_data *data);
void	perform_dda(t_data *data);
void	compute_projection(t_data *data);

//RAYCASTING
//void	show_dda_data(t_dda_data *d);
void	raycast_dda(t_data *data);
void	raycast_single_column(t_data *data, int x);

//FREE
void	free_data(t_data **data);
void	free_arr(char **arr);

//TEXTURES
void	init_textures(char **file, t_data *data);
void	parse_textures(char **file, t_data *data);
void	load_textures(t_data *data);
int		load_xpm(t_data *data, t_img *img, char *path);

//STAMINA
double	update_stamina(t_data *data, int moving, double dt);
void	draw_stamina_bar(t_data *data);

//WEAPON
void	init_weapon(t_data *data);
void	weapon_fire(t_data *data);
void	weapon_reload(t_data *data);
void	update_weapon(t_data *data, double moved, double dt);
void	draw_weapon(t_data *data);
void	draw_ammo(t_data *data);
void	gun_pose(t_data *data, t_sprite *s);
double	span(double u, double a, double b);
double	jolt(double u, double at, double len);
double	back_out(double t);
void	bob_offset(t_weapon *w, double *dx, double *dy);
void	sprite_point(t_sprite *s, double lx, double ly, double out[2]);
void	draw_sprite(t_data *data, t_sprite s);
void	draw_sprite_flat(t_data *data, t_sprite *s);

//INVENTORY / FISTS
void	init_inventory(t_weapon *w);
void	select_slot(t_data *data, int slot);
void	weapon_attack(t_data *data);
int		held_item(t_weapon *w);
int		can_act(t_weapon *w);
void	update_switch(t_weapon *w, double dt);
void	weapon_punch(t_data *data);
void	draw_fists(t_data *data, double drop);
void	draw_hotbar(t_data *data);

//UI / PAUSE MENU
void	draw_text(t_data *data, t_text t);
void	draw_text_center(t_data *data, t_text t, int width);
int		text_width(t_img *font, char *text);
int		button_width(int id);
void	key_name(int key, char *buf);
void	open_pause(t_data *data);
void	close_pause(t_data *data);
void	draw_pause_menu(t_data *data);
void	draw_settings(t_data *data);
void	draw_button(t_data *data, char *label, int id);
int		menu_button_at(t_data *data, int x, int y);
void	ui_pos(int id, t_coords *p);
char	*bind_label(int bind);
int		game_loop(t_data *data);
double	now_seconds(void);
void	menu_key(t_data *data, int key);
int		mouse_down(int button, int x, int y, t_data *data);
int		mouse_up(int button, int x, int y, t_data *data);
void	set_slider_from_mouse(t_data *data, int id, int x);
void	draw_slider(t_data *data, int id, char *label);
void	draw_label(t_data *data, char *label, int y);
void	draw_hint(t_data *data, char *text);
void	menu_click(t_data *data, int id, int x);
void	draw_crosshair_page(t_data *data);
void	draw_crosshair(t_data *data, int cx, int cy);
int		ch_color(int index);
char	*ch_color_name(int index);
char	*ch_style_name(int index);

//RENDER
int		ft_render_frame(t_data *data);
void	draw_hud(t_data *data);

int		ft_alloc_data(t_data *data, t_map *map);

#endif