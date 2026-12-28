/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_lem-in.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkieffer <nkieffer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:10:51 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/28 12:01:46 by nkieffer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_LEM_IN_H
# define PARSING_LEM_IN_H

// Gobal include
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

// Parse.c include
#include <ctype.h>
#include <errno.h>
#include <limits.h>

typedef struct Corridor Corridor;
typedef struct Room Room;
typedef struct Farm Farm;

struct Corridor
{
	Room *destination;
	Corridor *next;
};

struct Room
{
	char name[64];

	int coord_x;
	int coord_y;

	int distance;

	Corridor *corridors;
	Room *next;
};

struct Farm
{
	int ant_count;

	Room *start;
	Room *end;

	Room *rooms;
};

/* room.c */
Room *create_Room(char *name, int x, int y);
Room *find_Room(Farm *farm, char *name);
int add_Room(Farm *farm, Room *room);
int calculate_distances_to_end(Farm *farm);

/* corridor.c */
int connect_Rooms(Room *a, Room *b);

/* parse.c */
Farm *parse_Farm(FILE *file);

/* free.c */
void free_Farm(Farm *farm);

#endif
