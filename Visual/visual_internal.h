/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_internal.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:52:25 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/22 13:06:34 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VISUAL_INTERNAL_H
# define VISUAL_INTERNAL_H

# include "visual.h"

typedef struct s_position
{
	int x;
	int y;
}   Position;

typedef struct s_canvas
{
	char	*data;
	int	 width;
	int	 height;
	int	 min_x;
	int		max_x;
	int	 max_y;
}   Canvas;

/* draw_line variable struct */
typedef struct s_line
{
	int dx;
	int dy;
	int sx;
	int sy;
	int error;
	int e2;
	int x;
	int y;
	char symbol;
} Line;

/* init_canvas variable struct */
typedef struct s_init_canvas
{
	int min_x;
	int max_x;
	int min_y;
	int max_y;
	int max_label;
} Init;

/* visual_utils.c */
int		 init_canvas(Canvas *canvas, Farm *farm);
Position	get_room_position(Canvas *canvas, Room *room);

/* visual_draw.c */
void		draw_line(Canvas *canvas, Position a, Position b);
void		draw_room(Canvas *canvas, Room *room,
				Farm *farm, Position pos);
void		draw_farm(Canvas *canvas, Farm *farm);
void		print_canvas(Canvas *canvas);

#endif