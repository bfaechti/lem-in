/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_draw.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:53:25 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/28 15:12:20 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visual_internal.h"

void draw_line(Canvas *canvas, Position a, Position b)
{
	Line line;

	line.dx = abs(b.x - a.x);
	line.dy = abs(b.y - a.y);
	line.sx = (a.x < b.x) ? 1 : -1;
	line.sy = (a.y < b.y) ? 1 : -1;
	line.error = line.dx - line.dy;

	if (line.dy == 0)
		line.symbol = '-';
	else if (line.dx == 0)
		line.symbol = '|';
	else if ((b.x - a.x) * (b.y - a.y) > 0)
		line.symbol = '\\';
	else
		line.symbol = '/';

	line.x = a.x;
	line.y = a.y;

	while (1)
	{
		if (line.x >= 0 && line.x < canvas->width
			&& line.y >= 0 && line.y < canvas->height)
		{
			if (canvas->data[line.y * canvas->width + line.x] == ' ')
				canvas->data[line.y * canvas->width + line.x] = line.symbol;
			else if (canvas->data[line.y * canvas->width + line.x] != line.symbol)
				canvas->data[line.y * canvas->width + line.x] = '+';
		}

		if (line.x == b.x && line.y == b.y)
			break;

		line.e2 = 2 * line.error;

		if (line.e2 > -line.dy)
		{
			line.error -= line.dy;
			line.x += line.sx;
		}

		if (line.e2 < line.dx)
		{
			line.error += line.dx;
			line.y += line.sy;
		}
	}
}

void draw_room(Canvas *canvas, Room *room, Farm *farm, Position pos)
{
	char label[80];
	int len;
	int start;
	int i;

	if (room == farm->start)
		snprintf(label, sizeof(label), "[START]");
	else if (room == farm->end)
		snprintf(label, sizeof(label), "[END]");
	else
		snprintf(label, sizeof(label), "[%s, %d]", room->name, room->distance);

	len = (int)strlen(label);
	start = pos.x - len / 2;

	for (i = 0; i < len; i++)
	{
		if (start + i >= 0 && start + i < canvas->width
			&& pos.y >= 0 && pos.y < canvas->height)
			canvas->data[pos.y * canvas->width + start + i] = label[i];
	}
}

void draw_farm(Canvas *canvas, Farm *farm)
{
	Room *room;
	Corridor *corridor;
	Position a;
	Position b;

	room = farm->rooms;
	while (room)
	{
		a = get_room_position(canvas, room);
		corridor = room->corridors;
		while (corridor)
		{
			b = get_room_position(canvas, corridor->destination);
			draw_line(canvas, a, b);
			corridor = corridor->next;
		}
		room = room->next;
	}

	room = farm->rooms;
	while (room)
	{
		a = get_room_position(canvas, room);
		draw_room(canvas, room, farm, a);
		room = room->next;
	}
}

void print_canvas(Canvas *canvas)
{
	int x;
	int y;

	printf("\n--- ANT FARM VISUALIZATION ---\n");
	for (y = 0; y < canvas->height; y++)
	{
		x = canvas->width - 1;
		while (x >= 0 && canvas->data[y * canvas->width + x] == ' ')
			x--;

		for (int i = 0; i <= x; i++)
			putchar(canvas->data[y * canvas->width + i]);
		putchar('\n');
	}
	printf("------------------------------\n");
}
