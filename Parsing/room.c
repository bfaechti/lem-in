/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   room.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:13:29 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/21 14:25:56 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_lem-in.h"

Room *create_Room(char *name, int x, int y)
{
	Room *room;

	if (!name || strlen(name) >= sizeof(room->name))
		return (NULL);

	room = malloc(sizeof(Room));
	if (!room)
		return (NULL);

	snprintf(room->name, sizeof(room->name), "%s", name);
	room->coord_x = x;
	room->coord_y = y;
	room->distance = -1;
	room->corridors = NULL;
	room->next = NULL;

	return (room);
}

Room *find_Room(Farm *farm, char *name)
{
	Room *current;

	if (!farm || !name)
		return (NULL);

	current = farm->rooms;
	while (current)
	{
		if (strcmp(current->name, name) == 0)
			return (current);

		current = current->next;
	}

	return (NULL);
}

int add_Room(Farm *farm, Room *room)
{
	Room *current;

	if (!farm || !room)
		return (-1);

	if (find_Room(farm, room->name))
		return (-1);

	if (!farm->rooms)
	{
		farm->rooms = room;
		return (0);
	}

	current = farm->rooms;

	while (current->next)
		current = current->next;

	current->next = room;

	return (0);
}

int calculate_distances_to_end(Farm *farm)
{
	Room *room;
	Corridor *corridor;
	Room **queue;
	size_t room_count;
	size_t head;
	size_t tail;

	if (!farm || !farm->rooms || !farm->end)
		return (-1);
	room_count = 0;
	room = farm->rooms;
	while (room)
	{
		room->distance = -1;
		room_count++;
		room = room->next;
	}
	if (room_count > (size_t)-1 / sizeof(*queue))
		return (-1);
	queue = malloc(room_count * sizeof(*queue));
	if (!queue)
		return (-1);
	head = 0;
	tail = 0;
	farm->end->distance = 0;
	queue[tail++] = farm->end;
	while (head < tail)
	{
		room = queue[head++];
		corridor = room->corridors;
		while (corridor)
		{
			if (!corridor->destination)
			{
				free(queue);
				return (-1);
			}
			if (corridor->destination->distance == -1)
			{
				if (tail >= room_count || room->distance == INT_MAX)
				{
					free(queue);
					return (-1);
				}
				corridor->destination->distance = room->distance + 1;
				queue[tail++] = corridor->destination;
			}
			corridor = corridor->next;
		}
	}
	free(queue);
	return (0);
}
