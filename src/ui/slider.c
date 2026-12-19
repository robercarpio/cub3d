/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   slider.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/* Value a slider edits, and its range in mm[0]..mm[1] */
static int	*slider_value(t_data *data, int id, int mm[2])
{
	if (id == BTN_CH_SIZE)
	{
		mm[0] = CH_SIZE_MIN;
		mm[1] = CH_SIZE_MAX;
		return (&data->cross.size);
	}
	mm[0] = SENS_MIN;
	mm[1] = SENS_MAX;
	return (&data->sens);
}

void	set_slider_from_mouse(t_data *data, int id, int x)
{
	double		t;
	t_coords	p;
	int			mm[2];
	int			*value;

	value = slider_value(data, id, mm);
	ui_pos(id, &p);
	t = (double)(x - p.x) / button_width(id);
	t = fmax(0.0, fmin(1.0, t));
	*value = mm[0] + (int)(t * (mm[1] - mm[0]) + 0.5);
}

void	draw_label(t_data *data, char *label, int y)
{
	draw_text(data, (t_text){label, {SCREEN_WIDTH / 2 - 340,
		y + (BTN_H - data->ui.font.height / 6) / 2}, COL_UI_TEXT,
		&data->ui.font});
}

void	draw_slider(t_data *data, int id, char *label)
{
	t_coords	p;
	int			mm[2];
	int			*value;
	int			fill;
	char		*num;

	value = slider_value(data, id, mm);
	ui_pos(id, &p);
	fill = (*value - mm[0]) * (button_width(id) - 24) / (mm[1] - mm[0]);
	draw_rect(data, (t_coords){p.x, p.y + BTN_H / 2 - 5},
		(t_coords){button_width(id), 10}, COL_UI_BTN);
	draw_rect(data, (t_coords){p.x, p.y + BTN_H / 2 - 5},
		(t_coords){fill + 12, 10}, COL_UI_ACCENT);
	draw_rect(data, (t_coords){p.x + fill, p.y + 12}, (t_coords){24, 40},
		COL_UI_TEXT);
	num = ft_itoa(*value);
	draw_label(data, label, p.y);
	draw_text(data, (t_text){num, {p.x - 70, p.y
		+ (BTN_H - data->ui.font.height / 6) / 2}, COL_UI_ACCENT,
		&data->ui.font});
	free(num);
}
