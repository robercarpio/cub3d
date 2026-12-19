/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keynames.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcarpio-mamaratr <rcarpio-mamaratr@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 12:23:18 by rcarpio-mam       #+#    #+#             */
/*   Updated: 2026/02/26 13:17:01 by rcarpio-mam      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static char	*arrow_or_mod_name(int key)
{
	if (key == 65361)
		return ("LEFT");
	if (key == 65362)
		return ("UP");
	if (key == 65363)
		return ("RIGHT");
	if (key == 65364)
		return ("DOWN");
	if (key == 65505)
		return ("L-SHIFT");
	if (key == 65506)
		return ("R-SHIFT");
	if (key == 65507)
		return ("L-CTRL");
	if (key == 65508)
		return ("R-CTRL");
	if (key == 65513)
		return ("L-ALT");
	if (key == 65514)
		return ("R-ALT");
	return (NULL);
}

static char	*special_name(int key)
{
	if (key == 32)
		return ("SPACE");
	if (key == TAB_KEY)
		return ("TAB");
	if (key == 65509)
		return ("CAPS");
	if (key == 65293)
		return ("ENTER");
	if (key == 65288)
		return ("BACKSPACE");
	return (arrow_or_mod_name(key));
}

char	*bind_label(int bind)
{
	if (bind == BIND_FORWARD)
		return ("Forward");
	if (bind == BIND_BACK)
		return ("Backward");
	if (bind == BIND_LEFT)
		return ("Left");
	if (bind == BIND_RIGHT)
		return ("Right");
	return ("Sprint");
}

/* Human readable name of an X11 keysym, written into buf (>= 16 bytes) */
void	key_name(int key, char *buf)
{
	char	*name;
	char	*num;

	name = special_name(key);
	if (name)
	{
		ft_strlcpy(buf, name, 16);
		return ;
	}
	if (key > 32 && key < 127)
	{
		buf[0] = ft_toupper(key);
		buf[1] = '\0';
		return ;
	}
	num = ft_itoa(key);
	ft_strlcpy(buf, "KEY ", 16);
	if (num)
		ft_strlcat(buf, num, 16);
	free(num);
}
