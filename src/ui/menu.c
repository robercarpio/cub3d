/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Darkens the game and draws a framed panel of the given height */
static void	draw_panel(t_data *data, int height)
{
	t_coords	pos;

	darken_rect(data, (t_coords){0, 0},
		(t_coords){SCREEN_WIDTH, SCREEN_HEIGHT});
	pos.x = (SCREEN_WIDTH - MENU_W) / 2;
	pos.y = (SCREEN_HEIGHT - height) / 2;
	draw_rect(data, (t_coords){pos.x - 6, pos.y - 6},
		(t_coords){MENU_W + 12, height + 12}, COL_FRAME);
	draw_rect(data, pos, (t_coords){MENU_W, height}, COL_UI_BG);
}

static void	draw_title(t_data *data, char *title, int y)
{
	draw_text_center(data, (t_text){title, {0, y}, COL_UI_ACCENT,
		&data->ui.font_big}, SCREEN_WIDTH);
}

void	draw_button(t_data *data, char *label, int id)
{
	t_coords	pos;
	int			w;
	int			color;

	ui_pos(id, &pos);
	w = button_width(id);
	color = COL_UI_BTN;
	if (data->ui.hover == id && id == BTN_LEAVE)
		color = COL_UI_DANGER;
	else if (data->ui.hover == id || data->ui.capture == id - BTN_BIND)
		color = COL_UI_HOVER;
	draw_rect(data, (t_coords){pos.x - 3, pos.y - 3},
		(t_coords){w + 6, BTN_H + 6}, 0x1A120B);
	draw_rect(data, pos, (t_coords){w, BTN_H}, color);
	draw_text_center(data, (t_text){label, {pos.x, pos.y
		+ (BTN_H - data->ui.font.height / 6) / 2}, COL_UI_TEXT,
		&data->ui.font}, w);
}

void	draw_pause_menu(t_data *data)
{
	if (data->ui.page == PAGE_CROSSHAIR)
	{
		draw_panel(data, 800);
		draw_title(data, "CROSSHAIR", SCREEN_HEIGHT / 2 - 375);
		draw_crosshair_page(data);
		return ;
	}
	if (data->ui.page == PAGE_SETTINGS)
	{
		draw_panel(data, 800);
		draw_title(data, "SETTINGS", SCREEN_HEIGHT / 2 - 375);
		draw_settings(data);
		return ;
	}
	draw_panel(data, 460);
	draw_title(data, "PAUSED", SCREEN_HEIGHT / 2 - 210);
	draw_button(data, "Resume", BTN_RESUME);
	draw_button(data, "Settings", BTN_SETTINGS);
	draw_button(data, "Leave game", BTN_LEAVE);
}
