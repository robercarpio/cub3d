/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-cyepes <rcarpio-cyepes@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 10:56:39 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/24 14:32:38 by rcarpio-cye      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H
# define STRUCTS_H

# include "libft.h"

# include <fcntl.h>
# include <sys/time.h>
# include <math.h>

# define COLOR_RESET   "\033[0m"
# define COLOR_RED     "\033[1;31m"
# define COLOR_GREEN   "\033[1;32m"
# define COLOR_YELLOW  "\033[1;33m"
# define COLOR_BLUE    "\033[1;34m"
# define COLOR_MAGENTA "\033[1;35m"
# define COLOR_CYAN    "\033[1;36m"
# define COLOR_WHITE   "\033[1;37m"

//COLORES
# define RESET   "\033[0m"
# define BLUE    "\033[34m"
# define GREEN   "\033[32m"
# define YELLOW  "\033[33m"
# define MAGENTA "\033[35m"
# define RED     "\033[31m"
# define CYAN    "\033[36m"

# define DEBUG_MODE 1
# define SCREEN_WIDTH 1920
# define SCREEN_HEIGHT 1080
# define TEX_WIDTH 64
# define TEX_HEIGHT 64
# define MINIMAP_SIZE 200
# define MINIMAP_TILES 10
# define MINIMAP_TILE_SIZE 20
# define MINIMAP_X 20
# define MINIMAP_Y 20
# define TILE_SIZE 32
# define MAX_KEYCODE 65536
# define ESC 65307
# define W 119
# define A 97
# define S 115
# define D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define TAB_KEY 65289
# define KEY_E 101
# define UP 1
# define DOWN -1
# define LEFT -1
# define RIGHT 1
# define KEY_SHIFT_L 65505
# define KEY_SHIFT_R 65506
# define MOVE_SPEED 2.6
# define RUN_SPEED 4.6
# define ROT_SPEED 2.4
# define DOOR_REACH 1.6

//STAMINA (seconds)
# define STAMINA_DRAIN 3.0
# define STAMINA_REGEN 2.5
# define STAMINA_DELAY 0.8
# define STAMINA_RECOVER 0.3

//MOUSE SENSITIVITY (1..20, rotation = pixels * sens * SENS_UNIT)
# define SENS_DEFAULT 5
# define SENS_MIN 1
# define SENS_MAX 20
# define SENS_UNIT 0.00002

//PAUSE MENU
# define PAGE_MAIN 0
# define PAGE_SETTINGS 1
# define PAGE_CROSSHAIR 2
# define BTN_NONE -1
# define BTN_RESUME 0
# define BTN_SETTINGS 1
# define BTN_LEAVE 2
# define BTN_BIND 10
# define BTN_SLIDER 20
# define BTN_BACK 21
# define BTN_CROSS_PAGE 22
# define BTN_CH_STYLE 30
# define BTN_CH_COLOR 31
# define BTN_CH_SIZE 32
# define BTN_CH_OUTLINE 33
# define BTN_CH_BACK 34

//CROSSHAIR
# define CH_STYLES 5
# define CH_COLORS 6
# define CH_SIZE_MIN 1
# define CH_SIZE_MAX 10
# define MENU_W 760
# define BTN_W 440
# define BTN_H 64
# define COL_UI_BG 0x2B1D12
# define COL_UI_BTN 0x6B4A2B
# define COL_UI_HOVER 0xA8743F
# define COL_UI_TEXT 0xFFF1D0
# define COL_UI_ACCENT 0xF2C14E
# define COL_UI_DANGER 0xC0392B
# define PLAYER_RADIUS 0.01
# define DOOR_NONE 0
# define DOOR_CLOSED 1
# define DOOR_OPEN 2

//WEAPONS. Pixel art sprites (rendered at 1/6 resolution), scaled at runtime
# define KEY_R 114
# define KEY_1 49
# define GUN_SCALE 6
# define FLASH_SCALE 5
# define ICON_SCALE 3
# define BOB_STEP 0.8

//INVENTORY: slot 1 = hands, slot 2 = glock, slots 3..5 empty
# define SLOT_COUNT 5
# define ITEM_NONE 0
# define ITEM_FISTS 1
# define ITEM_GLOCK 2
# define HOLSTER_TIME 0.22
# define FIST_EQUIP 0.45
# define SLOT_SIZE 76
# define SLOT_GAP 10

//glock_idle.xpm anchors: grip (pivot) and muzzle, in sprite pixels. At rest
//the grip sits at GUN_SCREEN_* and the barrel line crosses the crosshair
# define GUN_GRIP_X 41.6
# define GUN_GRIP_Y 60.5
# define GUN_SCREEN_X 1324
# define GUN_SCREEN_Y 915
# define GUN_MUZZLE_X 4.8
# define GUN_MUZZLE_Y 7.5
# define FLASH_ANGLE -1.192

//GLOCK
# define EQUIP_TIME 0.85
# define EQUIP_RACK 0.55
# define MAG_SIZE 17
# define FIRE_DELAY 0.15

//RELOAD: flipbook reload_NN.xpm drawn at (RELOAD_X0, RELOAD_Y0) * GUN_SCALE.
//The magazine is seated (ammo refilled) at RL_INSERT seconds
# define RELOAD_FRAMES 34
# define RELOAD_FPS 20
# define RELOAD_TIME 1.7
# define RL_INSERT 0.88
# define RELOAD_X0 0
# define RELOAD_Y0 40

//FISTS: fist_r_NN / fist_l_NN, frame 0 is the guard
# define PUNCH_FRAMES 10
# define PUNCH_FPS 30
# define PUNCH_GAP 0.2
# define FIST_R_X0 151
# define FIST_L_X0 -70
# define FIST_Y0 88

//ISLAND PALETTE (minimap / bigmap)
# define COL_SEA 0x1E6FA8
# define COL_SEA_DARK 0x134B73
# define COL_SAND 0xE8D3A2
# define COL_WALL 0x4E7A32
# define COL_DOOR 0xB5652B
# define COL_DOOR_OPEN 0xF0B46A
# define COL_FRAME 0x5A3E22
# define COL_PLAYER 0xE53935

typedef enum e_bind
{
	BIND_FORWARD = 0,
	BIND_BACK,
	BIND_LEFT,
	BIND_RIGHT,
	BIND_SPRINT,
	BIND_COUNT
}	t_bind;

typedef struct s_stripe
{
	unsigned int	*frame;
	unsigned int	*tex_pixels;
	int				tex_pitch;
	double			wall_x;
	int				tex_x;
	int				tex_y;
	double			step;
	double			tex_pos;
	int				y;
}	t_stripe;

typedef enum e_tex_id
{
	TEX_NORTH = 0,
	TEX_SOUTH,
	TEX_WEST,
	TEX_EAST,
	TEX_DOOR,
	TEX_COUNT
}	t_tex_id;

// double	rayDirX;      Dirección X del rayo indiv (dir + plano * cameraX).
// double	rayDirY;      Dirección Y del rayo indiv.
// int		mapX;         Coordenada X entera de la celda actual en el mapa.
// int		mapY;         Coordenada Y entera de la celda actual en el mapa.
// double	sideDistX;    Dist acumulada hasta el próximo borde vertical (X).
// double	sideDistY;    Dist acumulada hasta el próximo borde horizontal (Y).
// double	deltaDistX;   Dist que rayo debe recorrer para cruzar 1 celda en X.
// double	deltaDistY;   Dist que rayo debe recorrer para cruzar 1 celda en Y.
// int		stepX;        Direc del salto en el mapa (-1 o 1) para el eje X.
// int		stepY;        Direc del salto en el mapa (-1 o 1) para el eje Y.
// int		side;         Indica si se chocó con un muro en X (0) o en Y (1).
// double	perpWallDist; Dist final proyectada para evitar efecto ojo de pez.

typedef struct s_dda_data
{
	double	raydir_x;
	double	raydir_y;
	int		map_x;
	int		map_y;
	double	sidedist_x;
	double	sidedist_y;
	double	deltadist_x;
	double	deltadist_y;
	int		step_x;
	int		step_y;
	int		side;
	double	perp_wall_dist;
	int		line_height;
	int		draw_start;
	int		draw_end;
	char	hit_type;
}	t_dda_data;

typedef struct s_coords
{
	int	x;
	int	y;
}	t_coords;

typedef struct s_img
{
	void	*img;
	void	*frame;
	char	*addr;
	int		width;
	int		height;
	int		bpp;
	int		line_length;
	int		endian;
}	t_img;

typedef struct s_texture
{
	char	*paths[TEX_COUNT];
	t_img	images[TEX_COUNT];
	char	*celling;
	char	*floor;
}	t_texture;

typedef struct s_map
{
	char			**map;
	unsigned int	floor_color;
	unsigned int	ceiling_color;
	int				m_width;
	int				m_height;
}	t_map;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_text
{
	char			*str;
	t_coords		pos;
	unsigned int	color;
	t_img			*font;
}	t_text;

typedef struct s_ui
{
	int		paused;
	int		page;
	int		hover;
	int		capture;
	int		dragging;
	int		mouse_x;
	int		mouse_y;
	t_img	font;
	t_img	font_big;
}	t_ui;

typedef struct s_cross
{
	int	style;
	int	color;
	int	size;
	int	outline;
}	t_cross;

typedef struct s_stamina
{
	double	value;
	double	delay;
	int		exhausted;
	int		running;
}	t_stamina;

/*
** A sprite drawn at (x, y) on screen: (px, py) is the pixel of the image
** that lands there, the image is scaled 'scale' times and rotated by
** angle (radians, clockwise) around that pixel.
*/
typedef struct s_sprite
{
	t_img	*img;
	double	x;
	double	y;
	double	px;
	double	py;
	double	angle;
	double	scale;
}	t_sprite;

/*
** slot: selected inventory slot (items[slot] is what is held), next_slot:
** the one being switched to while the current item is lowered (holster_t).
** fire_t / punch_t: seconds since the last shot / punch of each fist
** (0 right, 1 left). equip_t: since the held item was drawn. reload_t:
** since the reload started, -1 when not reloading. bob_phase advances with
** the distance walked (half a turn per step), bob_amp fades with movement.
*/
typedef struct s_weapon
{
	t_img	idle;
	t_img	fire;
	t_img	flash[2];
	t_img	reload[RELOAD_FRAMES];
	t_img	fist[2][PUNCH_FRAMES];
	t_img	icon_glock;
	t_img	icon_fist;
	int		items[SLOT_COUNT];
	int		slot;
	int		next_slot;
	int		ammo;
	int		flash_id;
	int		punch_hand;
	double	fire_t;
	double	reload_t;
	double	equip_t;
	double	holster_t;
	double	punch_t[2];
	double	bob_phase;
	double	bob_amp;
	double	clock;
}	t_weapon;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	int			*keys;
	int			width;
	int			height;
	int			mouse_x;
	int			show_bigmap;
	double		last_time;
	int			binds[BIND_COUNT];
	int			sens;
	t_stamina	stamina;
	t_weapon	weapon;
	t_cross		cross;
	t_ui		ui;
	t_map		*map;
	t_player	player;
	t_img		img;
	t_img		bgnd;
	t_img		msg_open;
	t_img		msg_close;
	t_img		floor_tex;
	int			can_open_door;
	t_texture	textures;
	t_dda_data	dda;
}	t_data;

#endif