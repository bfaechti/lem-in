/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   roomParsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 15:00:41 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/21 13:52:21 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Room Room;

typedef struct Corridor {
	Room *destination;
	struct Corridor *next;
} Corridor;

struct Room {
	char name[64];

	int coord_x;
	int coord_y;

	int distance;

	Corridor *corridor;
	Room *next;
};

struct Farm
{
	int ant_count;

	Room *start;
	Room *end;

	Room *rooms
};

Room *create_Room(int id, char *name, int x, int y)
{
	Room *room = malloc(sizeof(Room));
	if (!room)
		return (NULL);
	
	room->id = id;
	strncpy(room->name, name, sizeof(room->name) - 1);
}

Room *add_Corridor(Room *from, Room *to)
{

}



