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
