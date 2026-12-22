/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:53:02 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/22 13:10:53 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visual_internal.h"

static int get_label_size(Room *room)
{
	return ((int)strlen(room->name) + 2);
}

int init_canvas(Canvas *canvas, Farm *farm)
{
	Room *room;
	Init init;

	room = farm->rooms;
	init.min_x = room->coord_x;
	init.max_x = room->coord_x;
	init.min_y = room->coord_y;
	init.max_y = room->coord_y;
	init.max_label = 0;

	while (room)
	{
		if (room->coord_x < init.min_x)
			init.min_x = room->coord_x;
		if (room->coord_x > init.max_x)
			init.max_x = room->coord_x;
		if (room->coord_y < init.min_y)
			init.min_y = room->coord_y;
		if (room->coord_y > init.max_y)
			init.max_y = room->coord_y;
		if (get_label_size(room) > init.max_label)
			init.max_label = get_label_size(room);
		room = room->next;
	}

	canvas->min_x = init.min_x;
	canvas->max_x = init.max_x;
	canvas->max_y = init.max_y;

	canvas->width = (init.max_x - init.min_x) * SPACE_X + init.max_label + 4;
	canvas->height = (init.max_y - init.min_y) * SPACE_Y + 3;

	canvas->data = malloc((size_t)canvas->width * canvas->height);
	if (!canvas->data)
		return (-1);

	memset(canvas->data, ' ', (size_t)canvas->width * canvas->height);
	return (0);
}

Position get_room_position(Canvas *canvas, Room *room)
{
	Position pos;

	pos.x = (room->coord_x - canvas->min_x) * SPACE_X
	+ canvas->width / (canvas->max_x - canvas->min_x + 1) / 2;
	pos.y = (canvas->max_y - room->coord_y) * SPACE_Y + 1;

	return (pos);
}
