/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:10:22 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/21 14:33:04 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_lem-in.h"


#include "parsing_lem-in.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>

/* Convert a string into an integer */
static int parse_int(char *str, int *value)
{
	char *end;
	long number;

	errno = 0;
	number = strtol(str, &end, 10);

	if (str == end || errno == ERANGE)
		return (-1);

	while (*end && isspace((unsigned char)*end))
		end++;

	if (*end || number < INT_MIN || number > INT_MAX)
		return (-1);

	*value = (int)number;
	return (0);
}

/* Read a room definition: name x y */
static int parse_room_line(char *line, char *name,
	int *x, int *y)
{
	char extra;

	if (sscanf(line, "%63s %d %d %c",
			name, x, y, &extra) != 3)
		return (0);

	if (strchr(name, '-'))
		return (0);

	return (1);
}

/* Read a corridor definition: room1-room2 */
static int parse_corridor_line(char *line,
	char *room1, char *room2)
{
	char *dash;
	size_t len1;
	size_t len2;

	dash = strchr(line, '-');
	if (!dash || dash == line || strchr(dash + 1, '-'))
		return (-1);

	len1 = dash - line;
	len2 = strlen(dash + 1);

	if (len1 >= 64 || len2 == 0 || len2 >= 64)
		return (-1);

	if (strpbrk(line, " \t\r\n"))
		return (-1);

	if (strpbrk(dash + 1, " \t\r\n"))
		return (-1);

	memcpy(room1, line, len1);
	room1[len1] = '\0';

	memcpy(room2, dash + 1, len2 + 1);

	return (0);
}

/* First pass: create all rooms */
static int parse_rooms(FILE *file, Farm *farm)
{
	char *line;
	size_t capacity;
	char name[64];
	int x;
	int y;
	int pending;
	Room *room;

	line = NULL;
	capacity = 0;
	pending = 0;

	rewind(file);

	/* Skip ant count */
	if (getline(&line, &capacity, file) == -1)
		goto error;

	while (getline(&line, &capacity, file) != -1)
	{
		line[strcspn(line, "\r\n")] = '\0';

		if (line[0] == '\0')
			continue;

		/* Handle comments and special instructions */
		if (line[0] == '#')
		{
			if (strcmp(line, "##start") == 0)
			{
				if (pending || farm->start)
					goto error;
				pending = 1;
			}
			else if (strcmp(line, "##end") == 0)
			{
				if (pending || farm->end)
					goto error;
				pending = 2;
			}
			continue;
		}

		/* Corridor definitions are handled in pass two */
		if (strchr(line, '-'))
		{
			if (pending)
				goto error;
			continue;
		}

		if (!parse_room_line(line, name, &x, &y))
			goto error;

		room = create_Room(name, x, y);
		if (!room)
			goto error;

		if (add_Room(farm, room) == -1)
		{
			free(room);
			goto error;
		}

		if (pending == 1)
			farm->start = room;
		else if (pending == 2)
			farm->end = room;

		pending = 0;
	}

	free(line);

	if (pending || !farm->start || !farm->end)
		return (-1);

	return (0);

error:
	free(line);
	return (-1);
}

/* Second pass: create all corridors */
static int parse_corridors(FILE *file, Farm *farm)
{
	char *line;
	size_t capacity;
	char room1[64];
	char room2[64];
	Room *a;
	Room *b;

	line = NULL;
	capacity = 0;

	rewind(file);

	/* Skip ant count */
	if (getline(&line, &capacity, file) == -1)
		goto error;

	while (getline(&line, &capacity, file) != -1)
	{
		line[strcspn(line, "\r\n")] = '\0';

		if (line[0] == '\0' || line[0] == '#')
			continue;

		/* Ignore room definitions */
		if (!strchr(line, '-'))
			continue;

		if (parse_corridor_line(line, room1, room2) == -1)
			goto error;

		a = find_Room(farm, room1);
		b = find_Room(farm, room2);

		if (!a || !b)
			goto error;

		if (connect_Rooms(a, b) == -1)
			goto error;
	}

	free(line);
	return (0);

error:
	free(line);
	return (-1);
}

/* Main parsing function */
Farm *parse_Farm(FILE *file)
{
	Farm *farm;
	char *line;
	size_t capacity;
	int ant_count;

	if (!file || fseek(file, 0, SEEK_SET) != 0)
		return (NULL);

	farm = calloc(1, sizeof(Farm));
	if (!farm)
		return (NULL);

	line = NULL;
	capacity = 0;

	if (getline(&line, &capacity, file) == -1)
		goto error;

	if (parse_int(line, &ant_count) == -1 || ant_count <= 0)
		goto error;

	farm->ant_count = ant_count;

	free(line);
	line = NULL;

	if (parse_rooms(file, farm) == -1)
		goto error;

	if (parse_corridors(file, farm) == -1)
		goto error;

	return (farm);

error:
	free(line);
	free_Farm(farm);
	return (NULL);
}
